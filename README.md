# Motion-detection

An Arduino-based motion detection system using an IR (Infrared) sensor. Triggers a local LED/buzzer alarm and sends automated text alerts and phone calls to a configured mobile number. 

## 🚀 Features

* **Motion Sensing:** An IR (Infrared) sensor is an electronic device that detects infrared light emitted from objects in its view. It is commonly used for object detection, obstacle avoidance, and proximity sensing in embedded and robotics applications.
  * **Specifications:**
    * Operating Voltage: 3.3V – 5V DC
    * Detection Range: 2 cm to 30 cm (varies by model)
    * Output Type: Digital (HIGH/LOW)
    * Sensor Type: Active IR (uses IR LED and photodiode)
    * Response Time: < 1 ms
    * Adjustable Sensitivity: Yes

* **Local Alarms:** Instant physical alert via a loud buzzer. During message sending, the buzzer beeps each second for 10 continuous alert messages and beeps continuously during the calling stage. The same process happens for the flashing LEDs.

* **Remote Notifications (The Cellular Route):** By adding a tiny cellular module and a prepaid SIM card to your Arduino, your project becomes a standalone mobile device. It doesn't need a home Wi-Fi network to function.
  * **How It Works:**
    1. The IR sensor detects motion.
    2. The Arduino sends text commands (called AT Commands) via serial communication to the GSM module.
    3. The GSM module talks to the local cell tower to dial a number or send a text string.

---

## 🛠️ Hardware Components Required

* Arduino Board (Uno)
* IR (Infrared) Sensor Module
* Piezo Buzzer
* GSM SIM900A Module
* Breadboard and jumper wires
* External Power Supply

---

## ⚙️ How to Setup

### 1. Hardware Wiring

| Component | Component Pin / Terminal | Arduino / Power Pin |
| :--- | :--- | :--- |
| **Buzzer** | Anode (+) | Digital Pin 3 |
| **Buzzer** | Cathode (-) | GND |
| **GSM SIM900A** | RXD | Digital Pin 11 |
| **GSM SIM900A** | TXD | Digital Pin 10 |
| **GSM SIM900A** | VCC | 5V |
| **GSM SIM900A** | GND | GND |
| **IR Sensor** | VCC | 3.3V (External Power) |
| **IR Sensor** | GND | GND |
| **IR Sensor** | OUT | Digital Pin 2 |

### 2. Software Installation

1. Clone this repository or download the files.
2. Open the `.ino` file in the Arduino IDE.
3. Enter your phone number in the configuration variables.
4. Upload the code to your Arduino.
