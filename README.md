# MQ-2 Gas Detector with Arduino UNO + 16×2 LCD

A compact prototype gas/leak indicator built around an **MQ-2 combustible gas sensor module**, an **Arduino UNO (ATmega328P @ 16 MHz)**, and a **16×2 HD44780-compatible LCD** (4-bit mode). The system reads the MQ-2 analog output, compares it to a safety threshold, and shows a clear status message on the LCD while also driving the UNO’s built-in LED as a visual alarm. 

---

## What it does

- Continuously samples the MQ-2 analog signal on **A0** (0–5 V range).
- Displays the current raw ADC level on the LCD (`Lvl:<value>`).
- Shows:
  - `** GAS DETECT **` when gas is detected
  - `SAFE` otherwise
- Uses the built-in LED (pin 13 / `LED_BUILTIN`) as an indicator:
  - **Gas detected:** fast blink
  - **Safe:** LED stays ON

This is intended as a practical demo for locations like kitchens, storage rooms for gas cylinders, garages/workshops with fuels/solvents, etc.

---

## Hardware (BOM)

- Arduino UNO (ATmega328P)
- MQ-2 gas sensor **module** (with onboard heater + analog output)
- 16×2 LCD (HD44780 compatible, 4-bit interface)
- Potentiometer (typically **10 kΩ**, used for LCD contrast; other values can work)
- Breadboard + jumper wires
- USB cable (power + Serial Monitor)


---

## System overview

- **Sensor input:** MQ-2 analog output → Arduino ADC (A0).
- **UI:** LCD 16×2 displays live level + state.
- **Alarm/indicator:** Arduino `LED_BUILTIN`.

A schematic/block wiring reference is provided in `Schema Bloc.pdf`. 

---

## Wiring / Pinout

### MQ-2 module → Arduino UNO
| MQ-2 pin | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| AO (analog out) | A0 |

> Important: all modules must share a **common GND**, otherwise analog readings and LCD behavior can become unstable. 

### LCD 16×2 (HD44780, 4-bit) → Arduino UNO

Firmware uses:
```cpp
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
````

Meaning:

* RS = D12
* E  = D11
* D4 = D5
* D5 = D4
* D6 = D3
* D7 = D2

Recommended LCD side connections (standard HD44780 pinout):

| LCD pin | Function      | Connection                                           |
| ------- | ------------- | ---------------------------------------------------- |
| 1       | GND           | GND                                                  |
| 2       | VCC           | 5V                                                   |
| 3       | VO (contrast) | Pot wiper (middle pin)                               |
| 4       | RS            | D12                                                  |
| 5       | RW            | GND                                                  |
| 6       | E             | D11                                                  |
| 11      | D4            | D5                                                   |
| 12      | D5            | D4                                                   |
| 13      | D6            | D3                                                   |
| 14      | D7            | D2                                                   |
| 15      | LED+          | 5V (ideally through a resistor, depending on module) |
| 16      | LED−          | GND                                                  |

### LCD contrast potentiometer

* One outer leg → 5V
* Other outer leg → GND
* Middle leg (wiper) → LCD VO (pin 3)

---

## Firmware

Source: `senzor_gaz.ino`

Key parameters:

* `MQ2_PIN = A0`
* `GAS_THRESHOLD = 300`
* `Serial.begin(9600)`

Logic (as implemented):

* `raw = analogRead(A0)`
* `gasDetected = (raw <= GAS_THRESHOLD)`
* Prints debug to Serial Monitor: raw value + converted voltage
* LCD shows the level and status message
* LED behavior:

  * gas → blink 100 ms ON / 100 ms OFF
  * safe → LED ON, refresh delay 500 ms

The project report describes the same high-level behavior: threshold-based detection, LCD status message (“GAS DETECT” / “SAFE”), and rapid LED signaling when gas is present. 

---

## Setup & Run

1. **Assemble the circuit**

   * Follow the wiring table above.
   * Use the included photos/diagrams for guidance:

     * `Montaj fizic.jpg` (real build photo)
     * `Montaj ThinkerCAD.png` (Tinkercad layout)
     * `Schema Bloc.pdf` (schematic overview) 

2. **Upload the sketch**

   * Open `senzor_gaz.ino` in Arduino IDE.
   * Select **Board: Arduino UNO** and the correct COM port.
   * Upload.

3. **Observe output**

   * LCD first shows `Calibrating...` for ~2 seconds.
   * Then it continuously displays:

     * Line 1: `Lvl:<raw>`
     * Line 2: `SAFE` or `** GAS DETECT **`
   * Open **Serial Monitor @ 9600 baud** to see debug logs.

---

## Calibration & Notes (important for MQ-2)

* MQ-2 sensors require a **warm-up period (~20–60 seconds)** after power-up before readings become stable. During this time, values may be noisy or misleading. 
* The current firmware detects gas when `raw <= GAS_THRESHOLD`. If your MQ-2 module behaves inversely (many setups show **higher** ADC values with more gas), you can:

  * adjust the threshold, and/or
  * flip the comparison (use `raw >= GAS_THRESHOLD`).

---

## Power budget (measured/estimated)

Typical maximum consumption at 5 V (from the project analysis):

| Component               | Current (mA) | Power (mW) |
| ----------------------- | -----------: | ---------: |
| ATmega328P (RUN)        |           22 |        110 |
| LCD 16×2 (backlight ON) |           20 |        100 |
| MQ-2 heater             |          150 |        750 |
| MQ-2 logic + divider    |           ~1 |          5 |
| Arduino built-in LED    |            5 |         25 |
| **Total**               |   **198 mA** | **990 mW** |



Battery estimate (example from the report):

* Using **5× NiMH cells (1.2 V, 2500 mAh)** in series (~6 V pack) feeding the Arduino regulator:
* Estimated runtime ≈ **12.6 hours** at ~198 mA load. 

---

## Testing method used

A safe test approach is to spray deodorant near the sensor: its vapors can trigger MQ-2 detection without introducing open flame or dense smoke. 

---

## Possible improvements (power + robustness)

Ideas discussed in the documentation:

* Put ATmega328P into **idle/sleep** between samples (wake via watchdog) to reduce MCU consumption.
* Switch the MQ-2 **heater** via MOSFET and duty-cycle it (heater dominates power draw).
* Control LCD **backlight** with a transistor/MOSFET (turn on only when needed). 

---

## Safety disclaimer

This is a **prototype / educational project**, not a certified safety product. MQ-2 sensors are sensitive to many gases and require calibration for reliable concentration measurements. Do not rely on this device as the only protection in hazardous environments.

---

## Repository structure (suggested)

```
.
├── senzor_gaz.ino = code for the sensor
├── README.md = documentation
├── Schema Bloc.pdf = Block/schematic diagram showing the system architecture
├── Montaj fizic.jpg = Photo of the real breadboard setup (physical wiring/build reference)
├── Montaj ThinkerCAD.png = Tinkercad wiring/layout diagram used as a clear assembly guide.
└── testare.mp4 = Short demo video showing the system in operation (LCD status + LED behavior during SAFE vs GAS DETECT).
```

```

