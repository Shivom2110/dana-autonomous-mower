# Firmware Guide

## Hardware

- **Controller:** Arduino GIGA R1 WiFi (STM32H747, dual-core M7 + M4)
- **CAN transceiver:** SN65HVD230, RS pin tied to GND (high-speed mode)
- **CAN pins:** D94 = TX (FDCAN2), D93 = RX (FDCAN2)
- **CAN bus:** 250 kbit/s, CANopen, 120 Ω termination at both ends of the cable

## Build environment

Firmware uses [PlatformIO](https://platformio.org/). Install the PlatformIO IDE extension for VS Code or use the CLI.

```bash
cd phase3/cse/firmware/arduino
pio run -e giga_r1_m7_can_bench    # bench tool (see below)
pio run -e giga_r1_m7_web          # Wi-Fi HTTP API
```

Add `-t upload` to flash. The board must be in bootloader mode (double-press the white reset button on the GIGA).

## Build environments

### `giga_r1_m7_can_bench` — Interactive bench tool

Used for all Phase 3 testing including road driving. No Wi-Fi, no ignition/E-stop logic.

**Serial commands (115200 baud):**

| Command | Action |
|---------|--------|
| `s` | Start RPDO streaming; begin staged 2→4→6 power-up |
| `p` | Toggle pot (handle) control: left handle → left wheel, right handle → right wheel |
| `b` | Blades ON at 5000 RPM (both INV1 and INV2) |
| `B` | Blades OFF |
| `<rpm>` | Command all wheel inverters at this RPM (e.g. `1500`) |
| `x` | Stop all motors; streaming continues (contactor stays closed) |
| `q` | Stop all motors and streaming (contactor opens after RPDO timeout) |
| `i` | NMT Reset Communication to INV1 only (for commissioning without stopping stream) |
| `r` | CAN alarm reset to all inverters |
| `v` | Toggle raw CAN RX printing |
| `d` | Toggle fast ADC reading (10 Hz) for handle calibration |
| `l` | FDCAN loopback self-test (disconnect from inverter first) |

**Status output (every 1 s):**
```
INV1 deck: healthy=1 phase=2 mains=6 fault=91 level=4 pwm=1 mstate=4 rpm=187 dc=52.1 tx_err=0
INV2 deck: healthy=1 phase=2 mains=6 fault=0 level=0 pwm=1 mstate=4 rpm=187 dc=52.1 tx_err=0
INV3 drive L: healthy=1 phase=2 mains=6 fault=0 level=0 pwm=1 mstate=4 rpm=-1480 dc=52.1 tx_err=0
INV4 drive R: healthy=1 phase=2 mains=6 fault=0 level=0 pwm=1 mstate=4 rpm=1480 dc=52.1 tx_err=0
```

Key fields:
- `healthy=1` → inverter communicating and in a good state
- `mains=6` → power ready; motor can run
- `fault=0` → no fault (91 on INV1 is expected)
- `rpm` → actual motor RPM; wheel RPM = motor RPM / 30 (gearbox ratio 30:1)

### `giga_r1_m7_web` — Wi-Fi HTTP API

Arduino creates a Wi-Fi access point:
- **SSID:** SmartMow-GIGA
- **Password:** smartmow2026
- **IP:** 192.168.3.1

**HTTP API endpoints (all GET, JSON response):**

| Endpoint | Action |
|----------|--------|
| `GET /status` | Telemetry for all inverters (rpm, fault, dc, etc.) |
| `GET /arm` | Power-up sequence; contactor closes |
| `GET /drive?l=0.5&r=0.5` | Drive wheels; l and r are -1.0 to +1.0 (must repeat within 500 ms) |
| `GET /stop` | Stop wheels; stay armed |
| `GET /disarm` | Stop everything; return to Startup |
| `GET /blade?on=1` | Start blades at TM4_DECK_RPM |
| `GET /blade?keep=1` | Keep-alive for blades (must send every 1.5 s or blades stop) |
| `GET /blade?on=0` | Stop blades |

**Note:** This env uses `TM4_RPDO_PERIOD_MS = 20` (not 10) because 4 inverters × 4 RPDOs at 10 ms = ~88% CAN bus load causes TX overflow when the Wi-Fi stack stalls the CAN thread. At 20 ms the bus is at ~44% and all inverters stay healthy.

### `giga_r1_m7` — Full production controller (not yet tested on hardware)

Reads ignition (D2), E-stop (D3), deck switch (D4), and both handle pots (A0/A1). This is the env to use when the mower runs without a laptop. Not validated in Phase 3.

## Key configuration files

### `phase3/cse/firmware/arduino/src/tm4_config.h`

Defines the inverter network. CAN node IDs, RPDO/TPDO addresses, motor roles, and direction signs. **If you change inverter Slave IDs in SmartView, update this file to match.**

### `phase3/cse/firmware/arduino/src/pins.h`

Arduino pin assignments and handle ADC calibration. The right handle (A0) calibration constants are placeholders — recalibrate with the `d` command and a known neutral position before testing handle control.

## Typical first-run sequence

```
1. Flash giga_r1_m7_can_bench
2. Open serial monitor at 115200 baud
3. Turn on battery (key switch)
4. Type 's' → wait ~10 s for all 4 inverters to show mains=6
5. Type 'b' → blades spin at 5000 RPM
6. Type '3000' → wheels spin at 3000 motor RPM (~100 wheel RPM); this is the tested on-ground operating speed
7. Type 'x' → stop motors
8. Type 'q' → stop streaming (safe to cut power)
```

## Serial port

On macOS the port is `/dev/cu.usbmodem101` or `/dev/cu.usbmodem1101`. Check with:
```bash
ls /dev/cu.usbmodem*
```
It alternates between these two after each USB reconnect.
