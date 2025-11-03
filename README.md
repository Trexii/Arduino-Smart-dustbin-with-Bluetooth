# 🗑️ Arduino Smart Dustbin

An **Arduino-powered Smart Dustbin** that uses **ultrasonic sensors** and a **servo motor** to open its lid automatically when motion is detected.  
It also measures how full the bin is and sends data such as **fill percentage** and **open count** via serial or Bluetooth for smart monitoring.

---

## ✨ Features
- 🚪 **Automatic lid opening** when an object is detected near the bin  
- 📏 **Fill level detection** using a second ultrasonic sensor  
- 🔄 **Slow lid movement** with smooth servo control  
- 💡 **LED indicator** for proximity detection  
- 🧠 **Smart data output**: open count and bin fill percentage  
- 🔋 **Low-power design** (servo detaches when inactive)  
- 🧰 Ready for **Bluetooth integration** for remote monitoring  

---

## ⚙️ Hardware Requirements

| Component | Description |
|------------|-------------|
| **Microcontroller** | Arduino Uno / Nano / Mega |
| **Servo Motor** | For automatic lid control (connected to pin 9) |
| **Ultrasonic Sensor 1** | Detects nearby motion (Trigger A0, Echo A1) |
| **Ultrasonic Sensor 2** | Measures bin fill level (Trigger A2, Echo A3) |
| **LED** | Visual indicator (pin 10) |

---

## 🔌 Wiring Diagram (Pinout)

| Component | Arduino Pin | Function |
|------------|-------------|----------|
| HC-SR04 (Proximity) | A0 (Trig), A1 (Echo) | Object detection |
| HC-SR04 (Fill Level) | A2 (Trig), A3 (Echo) | Measure bin level |
| Servo Motor | D9 | Lid movement |
| LED | D10 | Indicator light |

**Power:**  
All components run on **5V** power from the Arduino.  
Servo should have a **separate power line** if it draws high current.

---

## 🧩 Key Variables

| Variable | Description |
|-----------|-------------|
| `dist` | Distance from proximity sensor |
| `dist2` | Distance from fill-level sensor |
| `fillPercent` | Calculated percentage of how full the bin is |
| `openCount` | Number of times the bin lid has opened |
| `binHeight` | Set to 15 cm (adjust as per your bin) |

---

## 📜 Code Features Overview

### 🔹 Proximity Detection
Detects when someone approaches the bin using the first ultrasonic sensor.  
If an object is within **30 cm**, the bin automatically opens.

```cpp
if (dist < 30) {
    servo.attach(9);
    servo.write(140);  // Open
    delay(2000);
}
