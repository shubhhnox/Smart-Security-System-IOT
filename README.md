# Smart Security System (IoT + AI Face Recognition)

An ESP32-based Smart Security System simulated on Wokwi that combines a PIR motion sensor with Python-based AI face recognition (OpenCV + DeepFace) over MQTT (HiveMQ) to prevent false alarms.

## How It Works
1. **Motion Detection:** The PIR sensor connected to the ESP32 detects movement and publishes a signal to the HiveMQ MQTT broker.
2. **Face Verification:** A local Python script (`security_cam.py`) receives the signal, captures a live frame via webcam, and compares it against `authorized.jpg` using DeepFace.
3. **Action:**
   - **Authorized Person:** Green LED turns ON for 3 seconds.
   - **Unauthorized Person:** Red LED and Piezo Buzzer (1000 Hz alarm) turn ON for 3 seconds.

## Pin Connections (ESP32)
| Component | Component Pin | ESP32 Pin | Function |
| :--- | :--- | :--- | :--- |
| **PIR Sensor** | `OUT (D)` | `GPIO 13` | Motion Input |
| **Piezo Buzzer** | `Positive (+)` | `GPIO 12` | 1000 Hz Alarm |
| **Green LED** | `Anode (+)` | `GPIO 14` | Access Granted |
| **Red LED** | `Anode (+)` | `GPIO 27` | Intruder Alert |

*(PIR `VCC` is connected to `5V`, and all `GND` / Cathode pins are connected to common `GND`.)*

## How to Run
1. **Wokwi Simulation:** Upload `wifi-scan.ino`, `diagram.json`, and `libraries.txt` to Wokwi and start the simulation.
2. **Install Python Libraries:**
   ```bash
   pip install opencv-python deepface paho-mqtt
