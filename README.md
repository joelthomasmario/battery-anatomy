---

# 🚗 BatteryX-Ray – Physics-Aware EV Battery Health Monitor

## 🔍 Overview

BatteryX-Ray is a physics-based EV battery monitoring prototype built on the **VSDSquadron Ultra (THEJAS32 RISC-V)** board.

Instead of using only threshold-based monitoring, this system estimates internal heat generation using the I²R (current squared × resistance) model to detect early thermal risk and battery degradation.

This is a lightweight edge-computing safety prototype designed for EV battery analytics.

---

## ⚙️ Hardware Used

* VSDSquadron Ultra (THEJAS32 RISC-V)
* ACS712 Current Sensor
* Relay Module
* Buck Converter (12V → 5V)
* Breadboard + Resistors (4.7kΩ divider)

---

## 🧠 Working Principle

1. Measure real-time current using ACS712.

2. Convert ADC value to voltage.

3. Compute current magnitude.

4. Estimate internal heat using:

   ```
   Heat = I² × R
   ```

5. Compute a simplified battery health score.

6. If heat exceeds safe threshold:

   * Relay cuts off load (safety isolation).

---

## 🔥 Why This Is Different

Most systems:

* Monitor temperature only
* React after overheating

BatteryX-Ray:

* Uses physics-based modeling
* Predicts internal heat generation
* Enables proactive safety cutoff

---

## 🛠️ Pin Connections

| Component   | VSD Pin    |
| ----------- | ---------- |
| ACS712 OUT  | A0         |
| Relay IN    | IO0_7      |
| ACS712 VCC  | 5V         |
| Relay VCC   | 5V         |
| All Grounds | Common GND |

Voltage divider used:

* 4.7kΩ + 4.7kΩ on ACS712 output (for 3.3V ADC safety)

---

## 📊 Safety Logic

* If heat > 8W → Relay OFF
* Health score degrades as heat increases
* Real-time monitoring via Serial output

---

## 🧪 Demo Output Example

```
Current: 1.82 A | Heat: 0.16 W | Health: 100 %
Current: 5.60 A | Heat: 1.56 W | Health: 70 %
Current: 9.20 A | Heat: 4.23 W | Health: 30 % (Relay Cut)
```

---

## 🚀 Future Improvements

* Add real temperature sensing
* Cloud dashboard integration
* Cell-level resistance estimation
* Predictive degradation modeling

---

## 🏁 Status

✔ Core sensing working
✔ Physics-based heat estimation
✔ Hardware safety cutoff implemented
✔ Edge processing on RISC-V

---
