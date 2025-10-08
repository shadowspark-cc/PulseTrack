#  PulseTrack – Arduino Pulse Rate Monitor

PulseTrack is a fun and educational Arduino project that measures your pulse rate in real time using a pulse sensor. It displays your BPM (Beats Per Minute) on a small OLED screen and optionally uses a buzzer or LED to indicate heartbeats or alerts. This project is perfect for learning about bio-sensing, electronics, and data visualization with Arduino.

⚠️ **Note:**  
This project is for educational and hobby purposes only. The pulse sensor used here is **not medical-grade**, so readings may not be fully accurate. It’s designed purely as a **learning prototype**.

---

## 🧠 Description
The PulseTrack system uses a pulse sensor to detect small changes in light caused by blood flow beneath your skin. Arduino Nano processes this signal to calculate your heartbeat rate (BPM) and displays it on an OLED screen. Optional LED and buzzer can be used for visual or sound indicators.

This project demonstrates the basics of **signal processing**, **sensor interfacing**, and **display control** — a great hands-on way to explore embedded systems and human-interactive electronics.

---

## ⚙️ Features
- Real-time BPM (Beats Per Minute) display  
- OLED screen for clear visualization  
- Optional LED blinks with each heartbeat  
- Optional buzzer beeps for alerts or feedback  
- Compact, simple, and beginner-friendly design  
- Excellent educational project for Arduino learners  

---

## 🔩 Components
- Arduino Nano / Uno  
- Pulse Sensor (e.g., Pulse Sensor Amped)  
- OLED Display (0.96" SSD1306)  
- Jumper Wires  
- Breadboard (optional)  
- Buzzer (optional)  
- LED (optional)  
- Power Source (USB / Battery)

---
## 🔌 Optional Buzzer and LED Wiring

Buzzer +  → D3  
Buzzer -  → GND  

LED +     → D4 (with 220Ω resistor)  
LED -     → GND
