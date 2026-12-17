# DANA Autonomous Lawn Mower — Complete Repository

**University of Toledo · EECS Senior Design · Sponsor: Dana Incorporated**

This repository contains everything a new Phase 4 team needs: firmware, hardware documentation, manuals, wiring, clone files, CAD, and tools — organized so you do not have to start from scratch.

---

## Project Status (end of Phase 3, December 2026)

| System | Status | Notes |
|--------|--------|-------|
| CANopen firmware (all 4 inverters) | **Working** | Tested on hardware; all 4 inverters run simultaneously, mower drives on the ground |
| Staged 2→4→6 power-up | **Working** | Contactor closes correctly every time |
| Handle control (both wheels) | **Working** | Left A1 → INV3, Right A0 → INV4 |
| Blade control (both deck motors) | **Working** | INV1 + INV2 configured and running at correct operating RPM |
| Wi-Fi remote control (SmartMow) | **Working** | Arduino serves HTTP API; website at smartmowwebsite.vercel.app |
| Hardware E-stop | **Implemented** | Opens contactor; tested |
| Drive wheel spin sensor commissioning | **Working** | INV3/INV4 encoders commissioned; mower drives on the ground |
| INV1 Driver Output 1 (fault=91) | **Known issue** | Hardware warning only; does not block operation |
| Autonomy (Phase 4) | **Designed** | Parts list submitted to Dana; see `hardware/bom/` for autonomy BOM |

---

## Repository Layout

```
dana-mower-complete/
│
├── phase1/
│   ├── cad/                         SolidWorks parts, STEP files, render pictures
│   ├── presentations/               Phase 1 project proposal decks
│   └── reports/                     Phase 1 final report
│
├── phase2/
│   ├── cad/                         Inverter plate, potentiometer, switch panel CAD
│   ├── images/                      Phase 2 build photos
│   ├── presentations/               Phase 2 final presentation (+ sd1/ subfolder)
│   ├── reports/                     final-report/, meetings/, sd1/, weekly/
│   └── software/                    Phase 2 Arduino sketches and IO spreadsheets
│
├── phase3/
│   │
│   ├── ee/                          EE team work (matches OneDrive EE Students Work)
│   │   ├── Clone files/             SmartView .clon files — LOAD THESE to restore inverter config
│   │   │   ├── Inverter_1_Deck.clon     INV1 — left blade, Slave ID 2
│   │   │   ├── Inverter_2_Deck.clon     INV2 — right blade, Slave ID 3 (controls contactor KM1)
│   │   │   ├── Inverter_3_Wheel.clon    INV3 — left drive wheel, Slave ID 4
│   │   │   └── Inverter_4_Wheel.clon    INV4 — right drive wheel, Slave ID 5
│   │   ├── Harness/                 Wire harness BOMs (R1, R2 revisions + older-versions/)
│   │   ├── Poster/                  EE team poster files
│   │   ├── Senior Design 1/         SD1 course deliverables (Aryan Kadam)
│   │   ├── Smartview/               SmartView user manual, fault list, setup guide, screenshots
│   │   ├── Test Videos/             Blade spin tests, directional test videos
│   │   ├── Weekly Reports/          12 weekly EE team status reports
│   │   ├── images/                  3rd Place Certificate, Lawnmower Image
│   │   ├── EE Senior Design 2 Final.pptx
│   │   ├── EE Senior Design 2 Final 1.pptx
│   │   └── EE-Final Techincal Report.pdf
│   │
│   ├── cse/                         CSE team work
│   │   ├── docs/                    Firmware guides, CAN node map, pin map, known issues
│   │   │   ├── firmware-guide.md        How to build and flash
│   │   │   ├── commissioning-guide.md   Step-by-step inverter commissioning in SmartView
│   │   │   ├── can-node-map.md          CAN node IDs, RPDO/TPDO addresses
│   │   │   ├── pin-map.md               Arduino GIGA R1 WiFi complete pin map
│   │   │   └── known-issues.md          Known hardware/firmware issues for Phase 4
│   │   ├── firmware/                Arduino GIGA R1 WiFi firmware (PlatformIO)
│   │   │   └── arduino/
│   │   │       ├── src/             All source files
│   │   │       └── platformio.ini   Three build envs: bench, web, full controller
│   │   ├── images/                  Team photos and Dec 14 test videos
│   │   ├── presentations/           Phase 3 final presentation, poster, sponsor meeting slides
│   │   ├── reports/                 Final report, Gantt chart, task tracker, weekly reports
│   │   ├── software/
│   │   │   ├── can-tools/           DBC file (GSL_DBC_v0.dbc), MATLAB debug script
│   │   │   ├── python-scripts/      Python CAN test scripts (requires python-can)
│   │   │   └── smartmow-mobile-app/ React Native mobile app (Expo)
│   │   └── testing/                 Unit test matrices, bench test videos
│   │
│   └── cad/                         Phase 3 SolidWorks parts (inverter plate, battery plate, etc.)
│
└── hardware/                        Shared hardware resources (all phases)
    ├── manuals/
    │   ├── inverter-tm4-ac-x1/      TM4 AC-X1 GEN1.5 user manual, powering guide, letter
    │   ├── motors/                  Drive motor (ES10S) and deck motor (LV-IPM-MK2) datasheets
    │   └── battery/                 BigBattery 48V Husky 2 manual
    ├── schematics/                  Electrical schematics, wiring diagrams, Visio files
    └── bom/                         Master BOM, autonomy BOM (Rev 1.5), power consumption
```

---

## Quick Start for Phase 4

### 1. Restore inverter configuration
If the inverters lose their settings (after a firmware swap, power fault, etc.):
1. Install SmartView — installer is in `phase3/ee/Smartview/`
2. Connect via USB or CANopen adapter to one inverter at a time
3. File → Open Configuration → load the matching `.clon` file from `phase3/ee/Clone files/`
4. Write to device; cycle power
5. See `phase3/cse/docs/commissioning-guide.md` for spin sensor commissioning after each load

### 2. Build and flash firmware
```bash
cd phase3/cse/firmware/arduino
# Bench tool (interactive serial monitor)
pio run -e giga_r1_m7_can_bench -t upload

# Wi-Fi HTTP API (SmartMow website)
pio run -e giga_r1_m7_web -t upload
```
See `phase3/cse/docs/firmware-guide.md` for serial commands and what each env does.

### 3. Run the mower
1. Turn on battery (key switch)
2. Open serial monitor at 115200 baud
3. Type `s` → staged power-up starts; wait for all 4 inverters to show mains=6
4. Type `b` → blades ON at 5000 RPM
5. Type `3000` → wheels at 3000 motor RPM (~100 wheel RPM); tested on-ground operating speed
6. Type `x` → stop motors; type `q` → stop streaming

---

## CAN Network Summary

| Inverter | Role | CAN Slave ID | RPDO1 | Contactor |
|----------|------|-------------|-------|-----------|
| INV1 | Left blade deck | 2 | 0x201 | — |
| INV2 | Right blade deck | 3 | 0x203 | KM1 wired to Driver Output 1 |
| INV3 | Left drive wheel | 4 | 0x204 | — |
| INV4 | Right drive wheel | 5 | 0x205 | — |

- Bus: CANopen, 250 kbit/s, twisted pair, 120 Ω termination at both ends
- Controller: Arduino GIGA R1 WiFi (STM32H747), FDCAN2 on D94 (TX) / D93 (RX)
- Transceiver: SN65HVD230, RS pin tied to GND

---

## Key Contacts (Phase 3)

| Name | Role |
|------|------|
| Shivom V Raskar | Firmware & autonomy architecture |
| Ayush Bandekar | Hardware & electrical integration |
| Shaan Kagadagar | SmartMow app & testing |
| Aryan Kadam | Electrical team |
| Surya Narayanan | Electrical team |
| Rakan Naser | Electrical team |
| Dr. Meysam Haghshenas | Advisor |
| Dr. Ashish Kharel | Senior Design coordinator |
| Suresh Natarajan, Alayna Barrera | Dana Incorporated |
| Jens | Dana — provided DBC file and CAN emulator guidance |
