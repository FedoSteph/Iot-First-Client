<p align="center">
  <img src="https://readme-typing-svg.herokuapp.com?font=Fira+Code&weight=600&size=28&duration=2500&pause=1000&color=00FF41&center=true&vCenter=true&width=650&height=50&lines=root%40devvinu%3A~%24+whoami;I'm+Vinu%2C+a+Developer;root%40devvinu%3A~%24+execute+build.sh;Curious+Problem+Solver" alt="Hacker Typing" width="100%" />
</p>
<p align="center">
  <img src="scanner.svg" alt="Animated Glowing Line" width="100%" />
</p>


# Smart Home Monitor & Premises Security System

A low-budget, real-time IoT home monitoring and security system built with **ESP32-C3**, **Firebase Realtime Database**, and a locally hosted **HTML / CSS / JS** dashboard.

---

## Features

- **Indoor Climate Monitoring:** Reads live **Temperature (`°C`)** and **Humidity (`%`)** using a `DHT11` sensor, highlighting warnings when temperature reaches `>= 31°C`.
- **3-Zone Security Detection:**
  - **Outside Premises Movement (`HC-SR501` PIR):** Shows an amber notice (*"Outside movement detected in premises"*) and browser notification without triggering the house-entry alarm.
  - **Door Entry (`MD0453` Magnetic Switch):** Triggers a pulsing red alert (*"Someone entered the house"*) with spoken voice and notification.
  - **Inside House Movement (`HC-SR501` PIR):** Triggers the pulsing red entry alert with spoken voice and notification.
- **Voice & Desktop Alerts:** Uses the browser's built-in **Web Speech API** (`speechSynthesis`) to speak *"Alert! Someone entered the house."* and **Notification API** for OS-level popups—no external bots or paid APIs required.
- **Activity Log:** Records timestamped security, outside-movement, and temperature events in Firebase `/home/logs`.

---

## Hardware & Wiring

### Components (Lowest Budget)
| Component | Qty | Purpose | Approx. Cost (LKR) |
| :--- | :---: | :--- | :---: |
| **ESP32-C3** *(DevKitM-1 / SuperMini)* | 1 | Wi-Fi microcontroller | Rs. 1,000 – 1,250 |
| **DHT11 Sensor Module** | 1 | Indoor temperature & humidity | Rs. 240 |
| **Magnetic Door Sensor (`MD0453`)** | 1 | Front door open/close detection | Rs. 200 |
| **HC-SR501 PIR Motion Sensor** | 2 | 1 Outside premises + 1 Inside house | Rs. 580 (Rs. 290 × 2) |
| **Core Electronics Total** | | | **Rs. 2,020 – 2,270** |

### ESP32-C3 Pinout
| Sensor | ESP32-C3 Pin | Power |
| :--- | :---: | :---: |
| **DHT11** | `GPIO 2` | `3.3V` |
| **Magnetic Door Switch (`MD0453`)** | `GPIO 3` | `GND` |
| **Outside PIR (`HC-SR501`)** | `GPIO 4` | `5V` (VBUS) |
| **Inside PIR (`HC-SR501`)** | `GPIO 5` | `5V` (VBUS) |

---

## Project Structure

```text
.
├── README.md
├── smart-home-monitoring-analysis.md     # Full scenario & architecture analysis
├── smart_home_esp32/
│   └── smart_home_esp32.ino              # Main ESP32-C3 + Firebase firmware
├── dashboard/
│   ├── index.html                        # White-themed dashboard UI
│   ├── style.css                         # Dashboard styles
│   └── app.js                            # Firebase listener, voice & notifications
└── tests/
    ├── esp32_test/esp32_test.ino         # Built-in LED blink test
    ├── dht11_test/dht11_test.ino         # DHT11 sensor test
    ├── MD0453_test/MD0453_test.ino       # Door switch test
    └── pir_test/pir_test.ino             # PIR motion sensor test
```

---

## Getting Started

### 1. Firebase Setup
1. Create a free project in the [Firebase Console](https://console.firebase.google.com/).
2. Enable **Realtime Database** and **Authentication (Email/Password)**.
3. Update `firebaseConfig` in `dashboard/app.js` and your credentials (`WIFI_SSID`, `WIFI_PASSWORD`, `API_KEY`, `DATABASE_URL`, `USER_EMAIL`, `USER_PASSWORD`) in `smart_home_esp32/smart_home_esp32.ino`.

### 2. Flash the ESP32-C3
1. Open `smart_home_esp32/smart_home_esp32.ino` in **Arduino IDE**.
2. Install libraries: **`Firebase ESP Client`** (by Mobizt) and **`DHT sensor library`** (by Adafruit).
3. If using an ESP32-C3 SuperMini, enable **Tools → USB CDC On Boot → Enabled**.
4. Upload the sketch and open **Serial Monitor (`115200` baud)**.

### 3. Run the Dashboard Locally
Start a local static server from the repository root (required for ES module imports):

```bash
python -m http.server 8000
```

Open `http://localhost:8000/dashboard/` in your browser and click once anywhere on the page to enable browser notifications and spoken voice alerts.
