# Known Issues and Phase 4 Handoff Notes

This document records every known hardware, firmware, and configuration issue at the end of Phase 3. Phase 4 should address these before putting the mower on the ground.

---

## Hardware issues

### INV1 — fault=91 (Drive Out1 Open), persistent
- **What it is:** INV1's Driver Output 1 (connector K1-26) is not wired to anything. The inverter detects an open output and raises fault=91 at level=4 (WARNING).
- **Impact:** None. Level=4 is a warning; it does not block motor operation. INV1 runs fine with this fault present.
- **Fix if desired:** Wire K1-26 on INV1 to a dummy load (resistor) or disable Driver Output 1 in SmartView. Do not wire it to the contactor — that is INV2's job.

### INV3/INV4 — spin sensor (encoder) not commissioned
- **What it is:** The drive wheel inverters (INV3, INV4) have SIN/COS encoders on the ES10S motors that were never commissioned in SmartView during Phase 3.
- **Impact:** The inverters run in sensorless mode, which works at bench RPM. At low speed or under load on the ground, sensorless control may hunt or stall. Speed accuracy is also reduced.
- **Fix:** Commission the spin sensors before ground driving. See `docs/commissioning-guide.md` Step 3. The inverters must be at mains=6 with the wheels spinning for commissioning to succeed.

### Right handle (A0) — pot needs replacement and recalibration
- **What it is:** The right handle's 10 kΩ potentiometer has a narrow forward range (~30 counts) making forward control coarse. A replacement pot was ordered at end of Phase 3 but not installed.
- **Impact:** Right wheel forward control is imprecise. Reverse control is functional.
- **Fix:** Replace the right handle pot with a new 10 kΩ unit. Recalibrate `POT_R_*` constants in `firmware/arduino/src/bench_can_test.cpp` using the `d` command. Update `pins.h` for the full controller env.

---

## Firmware issues

### Full controller env (`giga_r1_m7`) never validated on hardware
- **What it is:** The production firmware env that reads ignition (D2), E-stop (D3), deck switch (D4), and handles was never flashed and tested during Phase 3. All hardware testing used the bench env.
- **Impact:** Unknown. The logic exists and compiles but may have bugs.
- **Fix:** Flash `giga_r1_m7` and test the full ignition → handle → E-stop sequence on the bench before ground testing.

### CAN bus at ~88% load with 4 inverters at 10 ms RPDO
- **What it is:** 4 inverters × 4 RPDOs + SYNC at 10 ms = ~88% CAN bus utilization at 250 kbit/s.
- **Impact:** In the bench env, this is stable. In the Wi-Fi env, the Wi-Fi stack causes bursts that overflow the CAN TX queue → fault=74 on some inverters. This was fixed for the Wi-Fi env by using 20 ms RPDO period (`TM4_RPDO_PERIOD_MS_OVERRIDE=20`).
- **Fix for Phase 4:** If adding more CAN nodes (Jetson SYNC, ultrasonic controllers), raise the RPDO period in `tm4_config.h` or switch to 500 kbit/s CAN.

### Blade speed at 200 RPM is bench-only
- **What it is:** `TM4_DECK_RPM = 200` in `tm4_config.h` is a conservative bench test value. At 200 motor RPM the blades barely spin.
- **Impact:** Not safe to mow at this speed. Need to determine safe/rated deck RPM for the LV-IPM-MK2 motor.
- **Fix:** Increase `TM4_DECK_RPM` incrementally once motor specs are confirmed. Check the deck motor datasheet in `hardware/manuals/motors/`.

---

## Configuration notes for Phase 4

### RPDO IDs — INV1 is the exception
INV1 (Slave ID 2) uses base RPDO 0x201 (= 0x200 + 1), not 0x202. This is because Phase 2 configured it with "Node Id Added To PDO Id = OFF" and manually set 0x201. INV2–4 follow the standard pattern (0x200 + Slave ID). The Arduino firmware matches this. If you reload clone files and re-configure, make sure this setting is preserved.

### INV2 controls the contactor
INV2's Driver Output 1 (K1-26) is wired to main contactor KM1. If INV2 is not healthy or not at mains=6, the contactor stays open and no other inverter gets DC bus power. Commission INV2 first. Never disable INV2.

### Jetson serial watchdog (designed, not implemented)
The system architecture calls for a 1-second serial watchdog: if the Jetson stops sending JSON drive commands, the Arduino stops all motors. This logic exists in comments in `firmware/arduino/src/main.cpp` but was not implemented in Phase 3. Phase 4 must implement this before autonomous operation.

---

## Safety checklist before ground driving

- [ ] INV3/INV4 spin sensors commissioned in SmartView
- [ ] Right handle recalibrated after pot replacement
- [ ] Full controller env (`giga_r1_m7`) bench-tested with ignition, E-stop, deck switch
- [ ] E-stop confirmed to open contactor within 100 ms
- [ ] Parking brakes (24 V) confirmed to engage when motors are stopped
- [ ] Blade RPM validated against motor rated speed (not 200 RPM)
- [ ] Regen braking tested under load with DC bus voltage monitoring
- [ ] Jetson watchdog implemented and tested
