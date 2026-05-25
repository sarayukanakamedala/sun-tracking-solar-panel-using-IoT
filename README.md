# ☀️ Sun Tracking Solar Panel System

> Arduino Uno based automatic sun tracking solar panel using LDR sensors and a servo motor.

**Andhra Loyola Institute of Engineering & Technology**
Team: 23HP1A0505 · 23HP1A0510 · 23HP1A0515 · 23HP1A0520 · 23HP1A0525
Guide: K. Satish Sir

---

## 📌 About

Fixed solar panels lose efficiency because they can't follow the sun's movement across the sky. This project solves that with a **low-cost automatic sun tracking system** — two LDR sensors continuously detect which side has more sunlight, and the Arduino adjusts a servo motor to tilt the solar panel toward it.

---

## 🔧 Components

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno | 1 | Microcontroller / brain |
| Servo Motor (SG90) | 1 | Rotates the solar panel |
| LDR (Light Dependent Resistor) | 2 | Detects sunlight intensity |
| 10kΩ Resistor | 2 | Voltage divider with each LDR |
| Solar Panel (small) | 1 | Mounted on servo horn |
| Jumper Wires | several | Connections |
| Breadboard | 1 | Circuit assembly |

---

## 🔌 Wiring Diagram

```
LEFT LDR:
  One end  → 5V
  Other end → A0  (Arduino)
  10kΩ resistor between A0 and GND

RIGHT LDR:
  One end  → 5V
  Other end → A1  (Arduino)
  10kΩ resistor between A1 and GND

SERVO MOTOR:
  Signal (orange/yellow) → Pin 9
  VCC    (red)           → 5V
  GND    (brown/black)   → GND
```

---

## ⚙️ Working Principle

1. Two LDRs are placed on the left and right edges of the solar panel
2. Arduino reads analog values from both LDRs (0 = dark, 1023 = bright)
3. If **left LDR > right LDR** by more than the tolerance → servo moves panel **left**
4. If **right LDR > left LDR** by more than the tolerance → servo moves panel **right**
5. If both read similar values → panel is aligned with the sun → **hold position**
6. This repeats every 100ms throughout the day

---

## 🚀 How to Upload Code

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Open `sun_tracking_solar_panel.ino`
3. Go to **Tools → Board → Arduino Uno**
4. Go to **Tools → Port** → select your COM port
5. Click the **Upload** button (→ arrow)
6. Open **Serial Monitor** at **9600 baud** to see live LDR and servo values

---

## 📊 Results

- Panel continuously orients toward maximum sunlight
- Higher energy output compared to fixed solar panels
- Low cost — all components under ₹500 total
- Fully automatic, no manual adjustment needed

---

## 🌍 Applications

- Home & office solar power systems
- Solar street lighting
- Rural electrification
- Educational IoT projects

---

## 🛠️ Adjusting Sensitivity

In the code, change the `TOLERANCE` value:
```cpp
const int TOLERANCE = 30;  // increase → less sensitive, decrease → more sensitive
```
If the servo **jitters** even indoors → increase TOLERANCE to 50–80.
If tracking feels **too slow** → decrease TOLERANCE to 10–15.

---

## 📁 File Structure

```
sun-tracking-solar-panel/
├── sun_tracking_solar_panel.ino   ← Main Arduino code
└── README.md                      ← This file
```

---

## 📜 License
Open source for educational use.
