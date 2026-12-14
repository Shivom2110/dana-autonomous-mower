"""
Python replacement for Jens' MATLAB debugCAN.m

Requires:
    pip install python-can cantools

Also requires:
    - PEAK PCAN driver installed
    - The same DBC file used by MATLAB: GSL_DBC_v0.dbc
    - A PEAK PCAN-USB adapter

This reproduces the structure/logic of the MATLAB file.
"""

import time
import threading
import can
import cantools

DBC_PATH = "GSL_DBC_v0.dbc"
PCAN_CHANNEL = "PCAN_USBBUS1"
BITRATE = 250000          # Confirm actual bitrate before running
TX_PERIOD_S = 0.01        # 10 ms, same as MATLAB transmitPeriodic

db = cantools.database.load_file(DBC_PATH)

bus = can.Bus(
    interface="pcan",
    channel=PCAN_CHANNEL,
    bitrate=BITRATE,
)

print(f"Connected to {PCAN_CHANNEL} at {BITRATE} bit/s")

def encode_message(message_name, signal_values):
    msg_def = db.get_message_by_name(message_name)
    data = msg_def.encode(signal_values, strict=False)
    return can.Message(
        arbitration_id=msg_def.frame_id,
        data=data,
        is_extended_id=msg_def.is_extended_frame,
    )

def decode_message(msg):
    try:
        msg_def = db.get_message_by_frame_id(msg.arbitration_id)
        decoded = msg_def.decode(msg.data, decode_choices=False)
        return msg_def.name, decoded
    except Exception:
        return None, None

rpdo1_values = {
    "Request_for_Mains_State": 8,
}

rpdo2_values = {
    "Motor1_ControlModeReq": 0,
    "Motor1_PWMOutEnableReq": 0,
    "Motor1_RefSpeedTorque_EnableReq": 0,
    "Motor1_SpeedRef_Lim": 0,
    "Motor1_TorqueRef_Lim": 0,
    "Motor1_SpeedLimitReq": 0,
    "Motor1_EmergencyStopReq": 0,
    "Motor1_SafetStopReq": 0,
}

rpdo3_values = {}

rpdo4_values = {
    "Batt_Dischg_Curr_Limit": 20,
    "Batt_Chg_Curr_Limit": 0,
}

stop_event = threading.Event()

def periodic_sender():
    next_time = time.perf_counter()

    while not stop_event.is_set():
        messages = [
            encode_message("RPDO1", rpdo1_values),
            encode_message("RPDO2", rpdo2_values),
            encode_message("RPDO3", rpdo3_values),
            encode_message("RPDO4", rpdo4_values),
        ]

        for msg in messages:
            bus.send(msg)

        next_time += TX_PERIOD_S
        wait = next_time - time.perf_counter()

        if wait > 0:
            time.sleep(wait)
        else:
            next_time = time.perf_counter()

def print_received_messages(duration_s=4.0):
    end_time = time.monotonic() + duration_s

    while time.monotonic() < end_time:
        msg = bus.recv(timeout=0.2)

        if msg is None:
            continue

        print(
            f"RX ID=0x{msg.arbitration_id:X} "
            f"DLC={msg.dlc} "
            f"Data={msg.data.hex(' ')}"
        )

        name, signals = decode_message(msg)

        if name is not None:
            print(f"   {name}: {signals}")

def command_speed_mode(speed_rpm=200, torque_limit_pct=50):
    rpdo2_values.update({
        "Motor1_ControlModeReq": 1,
        "Motor1_PWMOutEnableReq": 1,
        "Motor1_RefSpeedTorque_EnableReq": 1,
        "Motor1_SpeedRef_Lim": speed_rpm,
        "Motor1_TorqueRef_Lim": torque_limit_pct,
        "Motor1_SpeedLimitReq": 0,
        "Motor1_EmergencyStopReq": 0,
        "Motor1_SafetStopReq": 0,
    })

def command_stop():
    rpdo2_values.update({
        "Motor1_ControlModeReq": 0,
        "Motor1_PWMOutEnableReq": 0,
        "Motor1_RefSpeedTorque_EnableReq": 0,
        "Motor1_SpeedRef_Lim": 0,
        "Motor1_TorqueRef_Lim": 0,
        "Motor1_SpeedLimitReq": 0,
        "Motor1_EmergencyStopReq": 0,
        "Motor1_SafetStopReq": 0,
    })

def enable_pwm_and_wait_for_confirmation(timeout_s=10.0):
    print("Phase 1: Sending mode switch request...")

    rpdo2_values["Motor1_PWMOutEnableReq"] = 1
    bus.send(encode_message("RPDO2", rpdo2_values))

    print("Waiting for node confirmation message...")

    deadline = time.monotonic() + timeout_s

    while time.monotonic() < deadline:
        msg = bus.recv(timeout=0.1)

        if msg is None:
            continue

        name, signals = decode_message(msg)

        if name == "TPDO4":
            if signals.get("Motor1_PWM_Output") == 1:
                print("Confirmation received! Node enabled.")
                rpdo2_values["Motor1_RefSpeedTorque_EnableReq"] = 1
                bus.send(encode_message("RPDO2", rpdo2_values))
                return True

    raise TimeoutError(
        "Sequence aborted: no TPDO4 confirmation "
        "with Motor1_PWM_Output == 1."
    )

if __name__ == "__main__":
    tx_thread = None

    try:
        tx_thread = threading.Thread(target=periodic_sender, daemon=True)
        tx_thread.start()

        print("Periodic RPDO1-RPDO4 transmission started.")
        print_received_messages(duration_s=2.0)

        # Deliberately does NOT auto-spin the motor.
        # After verifying wiring, CAN bitrate, DBC, current limits,
        # correct inverter/node, and E-stop, you could call:
        #
        # enable_pwm_and_wait_for_confirmation()
        # command_speed_mode(speed_rpm=200, torque_limit_pct=50)

        input("Press ENTER to stop CAN transmission...")

    finally:
        command_stop()
        time.sleep(0.05)
        stop_event.set()

        if tx_thread is not None:
            tx_thread.join(timeout=1.0)

        bus.shutdown()
        print("CAN interface shut down.")
