# Inverter Commissioning Guide

This documents the exact steps used in Phase 3 to commission all four TM4 AC-X1 inverters. Follow this whenever a clone file is loaded or a motor is replaced.

---

## Prerequisites

- SmartView installed (installer in `hardware/manuals/smartview/`)
- USB cable connected directly to the inverter's USB port (not through a hub)
- Arduino firmware running and streaming RPDOs (type `s` in bench serial monitor)
- Main contactor closed (dc bus at ~52 V showing on inverter)

---

## Step 1: Load clone file

1. Open SmartView → File → Open Configuration
2. Select the matching `.clon` file from `hardware/clone-files/`
3. Click **Write to device**
4. Power-cycle the inverter (key switch off → wait 5 s → on)

---

## Step 2: Verify basic settings

After power-on, in SmartView check:

| Setting | Expected value |
|---------|---------------|
| CAN Network > Slave ID | 2 (INV1), 3 (INV2), 4 (INV3), 5 (INV4) |
| CAN Network > Baud rate | 250 kbit/s |
| CAN Network > Node Id Added To PDO Id | OFF |
| RPDO1 COB-ID | 0x201 (INV1), 0x203 (INV2), 0x204 (INV3), 0x205 (INV4) |
| RPDO timeout | 100 ms |
| TPDO interval | 100 ms |
| Startup mode | Full autonomous (mains request 8) |

---

## Step 3: Commission the spin sensor (SIN/COS encoder)

This is required after every clone file load. Without it the inverter shows fault=110 (Spin Sensor Not Commissioned) and cannot advance to mains=6.

**IMPORTANT:** The inverter must be at mains=6 (PWM enabled, motor rotating) for commissioning to succeed. The Arduino firmware must be streaming RPDOs with the motor running.

1. Start Arduino streaming: type `s` in serial monitor, wait for mains=6 on this inverter
2. For blade inverters: type `b` in serial monitor to start blades
3. For wheel inverters: type `1500` to start wheels (or use `p` for handle control)
4. In SmartView → Commissioning → Spin Sensor:
   - Click **Start commissioning** while the motor is rotating
   - Wait for the offset angles to populate (takes ~5–10 seconds)
   - If it shows "wrong pole pair number": verify the motor type matches the clone file — deck motor uses LV-IPM-MK2 (pole pairs = 4), drive motor uses ES10S (pole pairs = 3)
   - Click **Write to device**
5. Stop the motor and power-cycle; the inverter should now show fault=0 (or just fault=91 for INV1 which is a hardware warning, not a commissioning issue)

### Commissioning order (Phase 3 experience)

Commission INV2 first — it controls the main contactor (KM1). If INV2 is in fault the contactor stays open and no other inverter gets DC bus power.

---

## Step 4: Verify motor direction

After commissioning:
- INV1 (left blade): positive RPM command → blade spins in cutting direction
- INV2 (right blade): positive RPM command → blade spins in cutting direction  
- INV3 (left wheel): negative RPM command in firmware = forward (direction = -1 in `tm4_config.h`)
- INV4 (right wheel): positive RPM command in firmware = forward (direction = +1)

If a motor spins backward, change the `direction` field in `firmware/arduino/src/tm4_config.h` (+1 or -1) and reflash. Do not change motor wiring.

---

## INV1 Known Issue: fault=91 (Drive Out1 Open)

INV1 always shows fault=91 at level=4 (WARNING). This is because Driver Output 1 (K1-26) on INV1 is not wired to anything. It is a hardware warning only and does **not** block motor operation. Fault=91 on INV1 is expected and normal.

On INV2, Driver Output 1 is wired to the main contactor KM1 — this is intentional.

---

## Fault code reference

See `hardware/manuals/smartview/DanaTM4Arz_FaultList_*.pdf` for the complete list. Most common faults in Phase 3:

| Code | Name | Cause | Fix |
|------|------|-------|-----|
| 110 | Spin Sensor Not Commissioned | Encoder not calibrated | Run commissioning (Step 3) |
| 91 | Drive Out1 Open | Driver Output 1 unwired | Expected on INV1; ignore |
| 74 | CO Synchro Lost | Arduino stopped sending SYNC (0x080) | Power-cycle inverters; ensure Arduino is streaming |
| 63 | RPDO Timeout | No RPDO received for 100 ms | Check CAN wiring; ensure Arduino is streaming |
| 43 | Pre-charge fault | DC bus came up too fast or too many inverters starting simultaneously | Use staged 2→4→6 sequence |
