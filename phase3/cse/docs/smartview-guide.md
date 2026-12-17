# SmartView and CAN Emulator Quick Reference

SmartView is Dana TM4's configuration and diagnostics tool for the AC-X1 inverters. This guide covers what Phase 3 needed most — for full details see the PDF manuals in `phase3/ee/Smartview/`.

---

## Installing SmartView

The installer zip is at `phase3/ee/Smartview/SmartView_Gsl_Installer.zip`. Extract and run the setup.

Requires Windows. On Mac: use a Windows VM or the lab PC.

---

## Connecting to an inverter

**USB (easiest for configuration):** Connect a USB-B cable from the inverter's front USB port to the laptop. SmartView auto-detects.

**CAN adapter:** Use a PEAK PCAN-USB or similar adapter. Set baud rate to 250 kbit/s. The DBC file for decoding CAN traffic is at `phase3/cse/software/can-tools/GSL_DBC_v0.dbc`.

---

## Key settings to verify after loading a clone file

Navigate to each section below in SmartView's left-panel tree:

### CAN Network
| Parameter | Value |
|-----------|-------|
| Slave ID | 2 / 3 / 4 / 5 (see CAN node map) |
| Baud rate | 250 kbit/s |
| Node Id Added To PDO Id | **OFF** (critical — if ON, all RPDO IDs shift by node ID) |
| RPDO timeout | 100 ms |
| TPDO period | 100 ms |

### PDOs
RPDO IDs must match what the Arduino firmware sends. Mismatch means the inverter never receives commands and stays at mains=1 forever. Verify:

| Inverter | RPDO1 | RPDO2 | RPDO3 | RPDO4 |
|----------|-------|-------|-------|-------|
| INV1 (Slave 2) | 0x201 | 0x301 | 0x401 | 0x501 |
| INV2 (Slave 3) | 0x203 | 0x303 | 0x403 | 0x503 |
| INV3 (Slave 4) | 0x204 | 0x304 | 0x404 | 0x504 |
| INV4 (Slave 5) | 0x205 | 0x305 | 0x405 | 0x505 |

**Note on INV1:** INV1 uses `Slave ID - 1` as its base RPDO ID (0x201 = 0x200 + 1), which differs from the pattern for INV2–4 (0x203 = 0x200 + 3). This is a quirk of how Phase 2 configured it. The firmware matches this.

### Startup / Power-up
- Startup mode: **Full autonomous** (mains request = 8)
- This allows the Arduino to advance mains through 2→4→6 via RPDO2 without key-switch pulses

### Driver Output (INV2 only)
INV2 Driver Output 1 (connector K1-26) is wired to the main contactor KM1. When INV2 is healthy and mains=6, it closes the contactor. This is why INV2 must be commissioned first.

---

## Reading live data

SmartView → Monitor → Oscilloscope lets you watch RPM, DC bus voltage, torque, fault codes in real time. Useful for diagnosing CAN timing issues.

---

## CAN emulator / bus analyzer

Jens provided a MATLAB script `phase3/cse/software/can-tools/debugCAN.m` and the DBC file `phase3/cse/software/can-tools/GSL_DBC_v0.dbc`. These decode raw CAN frames into human-readable fields using a PEAK PCAN-USB adapter.

For Python-based capture:
```bash
pip install python-can
python phase3/cse/software/python-scripts/debugCAN_python_can.py
```

This logs all CAN traffic to stdout. Useful when inverters are reporting faults that don't show up in SmartView.

---

## Common SmartView errors and what they mean

| Error | Meaning | Action |
|-------|---------|--------|
| "Device not found" | USB cable not seated or wrong COM port | Reseat cable; check Device Manager |
| "Communication error" | CAN baud mismatch | Verify 250 kbit/s on both sides |
| "Wrong pole pair number" | Motor type in clone file doesn't match physical motor | Verify motor PN; use the matching clone file |
| Spin sensor commissioning greyed out | Inverter not at mains=6 | Arduino must be streaming and motor must be running |
| Fault 74 (CO Synchro Lost) after flashing Arduino | Arduino lost the CAN bus during firmware upload | Power-cycle all inverters after flashing |

---

## Clone file details

The `.clon` files in `phase3/ee/Clone files/` are full inverter configuration snapshots. Loading one restores every parameter (CAN IDs, motor type, control limits, PDO mapping) to the Phase 3 working state.

**When to reload:**
- After a factory reset
- If an inverter shows unexpected fault=43 or fault=63 on startup
- If mains never advances past 1 even with the Arduino streaming
- After swapping a motor
