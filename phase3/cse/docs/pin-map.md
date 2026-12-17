# Arduino GIGA R1 WiFi Pin Map

**Board:** Arduino GIGA R1 WiFi (STM32H747XI, 3.3 V logic)

## Signal pins

| Pin | Signal | Connected to | Notes |
|-----|--------|-------------|-------|
| D2 | Ignition input | Key switch (SPST NO) | Active HIGH; enables motor commands |
| D3 | E-stop input | E-stop button (NC latching) + contactor coil | Active LOW; also cuts contactor hardware |
| D4 | Deck / blade switch | Deck switch (SPST) | Active HIGH; enables blade commands |
| D93 | FDCAN2 RX | SN65HVD230 R (receive) | CAN receive |
| D94 | FDCAN2 TX | SN65HVD230 D (transmit) | CAN transmit |
| A0 | Right handle pot | 10 kΩ pot, wiper | Forward = decreasing ADC |
| A1 | Left handle pot | 10 kΩ pot, wiper | Forward = increasing ADC |

## Power

| Pin | Function |
|-----|---------|
| VCC (3.3 V) | Supplies SN65HVD230 VCC; also pot reference via 3.3 V rail |
| GND | Common ground (SN65HVD230 GND, pot GND, Jetson GND) |

## SN65HVD230 wiring

| SN65HVD230 pin | Connected to |
|----------------|-------------|
| VCC | 3.3 V |
| GND | GND |
| D (TX) | Arduino D94 |
| R (RX) | Arduino D93 |
| RS | GND (high-speed mode; do NOT leave floating) |
| CANH | CAN bus H wire |
| CANL | CAN bus L wire |

## Handle pot ADC calibration (Phase 3 measured values)

These are in `phase3/cse/firmware/arduino/src/pins.h`. Recalibrate with the `d` command in bench tool.

| Parameter | Left handle (A1) | Right handle (A0) |
|-----------|-----------------|------------------|
| Neutral ADC | 4060 | 700 |
| Forward direction | Increasing ADC | Decreasing ADC |
| Deadband | 12 counts | 20 counts |
| Forward range | 32 counts | 120 counts |
| Reverse range | 252 counts | 64 counts |

**Note:** The right handle (A0) calibration in `bench_can_test.cpp` uses different constants (`POT_R_*`) from the full controller. The bench tool POT_R values are placeholders pending a new 10 kΩ pot installation. The `pins.h` values are for the full controller env and were measured in Phase 3.

## Jetson serial (Phase 4)

| Pin | Signal |
|-----|--------|
| USB3 (Serial) | Jetson USB-B → Arduino USB-C |

Baud rate: 115200. JSON frames. 1 s watchdog: if Jetson goes silent, Arduino stops all motors.

## CAN termination

120 Ω resistors must be installed at both ends of the CAN bus cable. The inverter end has built-in termination; add a 120 Ω resistor at the Arduino/transceiver end between CANH and CANL.
