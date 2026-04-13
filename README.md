# 🚗 Smart IoT Parking System (ESP32 + Blynk)

## 📄 Description
This project is a **Smart Parking System** built using ESP32, IR sensors, and Blynk IoT platform.  
It automatically manages vehicle entry and exit, counts parked cars, and displays available spaces in real-time.

The system uses a **servo motor as a gate**, **LCD for display**, and **Blynk mobile app** for remote monitoring.  
It also includes **LED indicators and buzzer alerts** when parking is full.

---

## 📌 Features
- 🚗 Automatic car entry and exit detection  
- 🔢 Real-time parking counter  
- 📱 Blynk app monitoring (IoT)  
- 🚦 Green/Red LED indicators  
- 🔔 Buzzer alert when full  
- 🖥️ LCD live display  
- 🚪 Automatic gate using servo  
- 📊 Parking slots shown in Blynk (V0–V4)

---

## 🛠️ Components Used
- ESP32  
- IR Sensors (2x)  
- Servo Motor  
- 16x2 LCD (I2C)  
- LEDs (Red & Green)  
- Buzzer  
- Jumper Wires  

---

## ⚙️ Working Principle

### 🚪 Entry
- Car detected by entry sensor  
- Gate opens  
- Car count increases  
- LCD & Blynk update  

### 🚫 Full Parking
- If max limit reached:
  - Entry blocked  
  - Buzzer ON  
  - LCD shows "Parking Full"  

### 🚗 Exit
- Car detected leaving  
- Gate opens  
- Car count decreases  
- Space updates  

---

## 🔌 Pin Configuration

| Component     | Pin |
|--------------|----|
| IR Entry     | 27 |
| IR Inside    | 26 |
| Green LED    | 13 |
| Red LED      | 12 |
| Buzzer       | 14 |
| Servo        | 5  |

---

## 📲 Blynk Setup
- Create project in Blynk  
- Add Virtual LEDs:
  - V0, V1, V2, V3, V4  
- Replace credentials in code:
  - `BLYNK_AUTH_TOKEN`
  - `WiFi SSID`
  - `Password`
