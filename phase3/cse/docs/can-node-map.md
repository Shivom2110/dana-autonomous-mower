# CAN Node Map

## Network parameters

| Parameter | Value |
|-----------|-------|
| Protocol | CANopen |
| Baud rate | 250 kbit/s |
| Bus cable | Twisted pair, shielded |
| Termination | 120 Ω at both ends |
| Controller | Arduino GIGA R1 WiFi (FDCAN2) |
| Transceiver | SN65HVD230 (RS → GND for high-speed mode) |
| CAN TX pin | D94 |
| CAN RX pin | D93 |
| SYNC period | 10 ms (COB-ID 0x080) |
| RPDO period | 10 ms bench / 20 ms Wi-Fi env |

## Node table

| Inverter | Label | Slave ID | Motor | Motor PN |
|----------|-------|----------|-------|----------|
| INV1 | Left blade deck | **2** | LV-IPM-MK2 deck motor | — |
| INV2 | Right blade deck | **3** | LV-IPM-MK2 deck motor | — |
| INV3 | Left drive wheel | **4** | Spicer ES10S | ES10SAECA310B34 |
| INV4 | Right drive wheel | **5** | Spicer ES10S | ES10SAECA310B34 |

## RPDO IDs (Arduino → Inverter)

Each inverter has 4 RPDOs. All 4 must be received within 100 ms or the inverter faults with code 63.

| Inverter | RPDO1 | RPDO2 | RPDO3 | RPDO4 |
|----------|-------|-------|-------|-------|
| INV1 | 0x201 | 0x301 | 0x401 | 0x501 |
| INV2 | 0x203 | 0x303 | 0x403 | 0x503 |
| INV3 | 0x204 | 0x304 | 0x404 | 0x504 |
| INV4 | 0x205 | 0x305 | 0x405 | 0x505 |

**RPDO2 encoding (mains request / power-up sequence):**
- Bytes 0–1: speed command (int16, RPM × 4)
- Bytes 2–3: torque limit (uint16)
- Byte 4: mains request (2 = Startup, 4 = Pre-operational, 6 = Power Ready)
- Byte 5: discharge current limit (A)
- Byte 6: charge current limit (A)
- Byte 7: droop %

## TPDO IDs (Inverter → Arduino)

| Inverter | TPDO1 (status) | TPDO3 (rpm/dc) | TPDO4 (fault) |
|----------|---------------|----------------|---------------|
| INV1 | 0x182 | 0x382 | 0x482 |
| INV2 | 0x183 | 0x383 | 0x483 |
| INV3 | 0x184 | 0x384 | 0x484 |
| INV4 | 0x185 | 0x385 | 0x485 |

## Mains state machine

| Mains value | State | Meaning |
|-------------|-------|---------|
| 1 | STARTUP | Idle; waiting for mains request |
| 2 | CHARGING | Pre-charge in progress |
| 3 | PRE-CHARGE DONE | Pre-charge complete |
| 4 | PRE-OPERATIONAL | DC bus energized, not ready for PWM |
| 5 | OPERATIONAL | Transitioning to ready |
| 6 | POWER READY | Motor can run; PWM enabled |

The Arduino sends the staged sequence: request 2 → wait → request 4 → wait → request 6. Each inverter advances independently based on what it receives.

## NMT messages

| COB-ID | Data | Action |
|--------|------|--------|
| 0x000 | [0x82, nodeId] | Reset Communication (single node) |
| 0x000 | [0x82, 0x00] | Reset Communication (all nodes) |
| 0x000 | [0x01, nodeId] | Start node |

The Arduino firmware implements `Tm4Can::resetNode(nodeId)` for targeted per-inverter resets without disrupting the RPDO stream. See `phase3/cse/firmware/arduino/src/tm4_can.h`.
