# Eddy Current-Based Non-Contact Thickness Measurement System

> **Adaptive Piecewise Linear Calibration for Low-Cost Eddy Current Thickness Measurement Using an ESP32**

## Overview
Thickness measurement is a critical requirement in manufacturing, quality inspection, and non-destructive testing (NDT). Conventional contact-based methods can damage delicate surfaces or require physical access to both sides of the target material. 

This project implements a low-cost, non-contact eddy current thickness measurement system using an air-core sensing coil driven by a **74HC04-based LC oscillator** and an **ESP32**. When a conductive metal sheet is brought near the sensing coil, induced eddy currents oppose the magnetic field and alter the effective inductance of the coil, shifting the resonant oscillation frequency. The ESP32 measures this frequency shift in real time and estimates material thickness (`0–5 mm`) via **piecewise linear interpolation** against stored calibration points.

---

## Key Features & Novelty
* **Low-Cost Air-Core Sensing Coil:** Uses a custom-wound air-core inductor instead of expensive commercial eddy current probes.
* **Frequency-Domain Sensing:** Measures oscillator frequency shifts rather than analog voltage amplitude, improving noise immunity and simplifying microcontroller interfacing.
* **Piecewise Linear Interpolation:** Accounts for the non-linear inductance-vs-thickness response of eddy current sensors by interpolating between experimentally calibrated reference points.
* **Real-Time Embedded Processing:** Leverages the ESP32's hardware timer/frequency counter peripherals for fast measurement and serial output.

---

## System Architecture & Workflow

```mermaid
flowchart TD
    subgraph Calibration Phase
        A[Known Thickness Sample<br/>Steel Feeler Gauge] --> B[LC Oscillator<br/>74HC04 + Air-Core Coil]
        B -->|Resonant Frequency| C[ESP32 Frequency Counter]
        C -->|Map & Store| D[(Calibration Lookup Table)]
    end

    subgraph Measurement Phase
        E[Unknown Metal Sheet] --> F[LC Oscillator]
        F -->|Shifted Frequency| G[ESP32 Frequency Counter]
        G --> H[Piecewise Linear Interpolation]
        D -.-> H
        H --> I[Estimated Thickness Output<br/>Serial Monitor / Display]
    end
```

### Methodology
1. **Oscillator Generation:** Drive an LC tank circuit (custom air-core sensing coil + `220 pF` capacitors) using a `74HC04` hex inverter to produce a stable square/oscillation signal.
2. **Calibration:** Place conductive metal samples of known thickness (steel feeler gauges) at a fixed liftoff distance from the sensing coil and record the corresponding oscillator frequencies.
3. **Lookup Storage:** Store the `(frequency, thickness)` calibration pairs in the ESP32 firmware.
4. **Thickness Estimation:** Measure the unknown sample's oscillator frequency using the ESP32 timer/counter and compute thickness via linear interpolation between the two nearest calibration points.
5. **Visualization:** Output the measured frequency and interpolated thickness (`0–5 mm` range) to the Serial Monitor/Plotter or display module.

---

## Hardware & Software Stack

### Hardware Components
* **Microcontroller:** ESP32 Development Board (ESP32-S2 / ESP32)
* **Oscillator IC:** `74HC04` Hex Inverter (configured as an LC oscillator with `1M` and `1k` feedback/damping resistors)
* **Sensor:** Custom air-core sensing coil (`L1`)
* **Passive Components:** `220 pF` capacitors (`C1`), resistors (`1MΩ`, `1kΩ`)
* **Calibration Standards:** Steel feeler gauge set (`0–5 mm`)
* **Prototyping:** Breadboard & regulated `3.3V` power supply

### Software & Tools
* **Firmware:** Embedded C/C++ (Arduino IDE)
* **Peripherals Used:** ESP32 Hardware Timer / Pulse Counter (`PCNT`) for frequency measurement
* **EDA / Schematics:** KiCad 7.0 (`mini_inverter.kicad_sch`)
* **Visualization:** Arduino Serial Plotter / Serial Monitor

---

## Schematics
> *Note: Place your exported KiCad schematic PNG (`docs/schematic.png`) and hardware setup photo (`docs/setup.jpg`) in a `docs/` folder in your repository to render them below.*

```text
docs/
├── schematic.png      # 74HC04 LC Oscillator + ESP32-S2 interface
└── setup.jpg          # Air-core coil & feeler gauge test bench
```

---

## Getting Started

### 1. Hardware Connections
1. Connect the air-core sensing coil (`L1`) in parallel with the `220 pF` capacitor (`C1`) to form the LC tank.
2. Wire the tank circuit across the `74HC04` inverter stages (`U3A`, `U3B`) with the `1MΩ` (`R1`) and `1kΩ` (`R2`) resistors to sustain oscillation (powered at `3.3V` to match ESP32 logic levels).
3. Connect the buffered oscillator output (`U3B` pin 4) to the designated frequency-capture GPIO pin on the ESP32.

### 2. Flashing the Firmware
1. Clone this repository:
   ```bash
   git clone https://github.com<your-username>/eddy-current-thickness-sensor.git
   ```
2. Open the firmware `.ino` / `.cpp` file in **Arduino IDE** (or PlatformIO).
3. Update the calibration lookup array with your measured `(frequency_Hz, thickness_mm)` values from the feeler gauge tests.
4. Select your ESP32 board and COM port, then upload the sketch.

---

## Expected Results & Performance
* Reliably detects shifts in LC oscillator resonant frequency when conductive metallic sheets are placed near the sensing coil.
* Estimates metal thickness across a calibrated range of **`0–5 mm`** using piecewise linear interpolation.
* Demonstrates a reproducible, low-cost prototype suitable for educational instrumentation labs and basic non-destructive evaluation.

---

## Applications
* Non-Destructive Testing (NDT) of conductive sheets and coatings
* Manufacturing Quality Control & Sorting
* Metal Sheet Thickness Inspection
* Industrial Automation & Proximity Sensing
* Educational Instrumentation & Sensor Labs

---

## Team
* **Abhinav Lad** (`25BEI0014`)
* **Joy Ekansh** (`25BEI0018`)
