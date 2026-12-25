# 💊 Smart Medication Reminder

A comprehensive open-source smart medical assistant designed to improve patient adherence, tracking, and safety. This repository hosts all files required to build, test, and run the system.

## 🚀 Project Overview
* **The Problem:** [Briefly describe the medical issue or non-adherence problem you are solving]
* **The Solution:** [Briefly explain how your device works to solve this problem]

## 🛠️ System Components
* **Software:** Located in `/software`. Contains the device firmware and application configurations.
* **Hardware:** Located in `/hardware`. Contains wiring schematics, pinout guides, and component lists.
* **Documentation:** Located in `/docs`. Includes presentation slides, process logs, and project imagery.

---

## 🕹️ Project Simulation
Click on the link below to access the simulation of the project on Wokwi:
[Click here for the Wokwi Simulation!](https://wokwi.com/projects/478544976073801729)

## 🔌 Wiring Diagram
[![Wiring Diagram](hardware/Wiring_Diagram.png)](hardware/Wiring_Diagram.png)

## 🖼️ Project Photo
[![Project Photo](hardware/Smart_Medication_Reminder_Image.jpg)](hardware/Smart_Medication_Reminder_Image.jpg)

---

## 📦 Getting Started

### Prerequisites
List the hardware tools and software IDEs needed to get started:
* Arduino IDE (v2.0 or higher)
* Materials listed below:

-Arduino Uno (microcontroller): Operating voltage: 5 V; recommended input voltage: 7–12 V; maximum current per I/O pin: 20 mA. [1]

-DS1307 RTC module (timekeeping): Typically powered at 5 V; RTC chip active current: approximately 1.5 mA. [2]

-Power MB V2 with 9 V battery (power source): Battery voltage: 9 V nominal. Output voltage, maximum current, and power depend on the power module's specifications.

-Passive buzzer (alert): Will be powered by 5V directly.

-LEDs (visual alerts): Typical forward voltage: approximately 2–3.3 V; operating current: approximately 5–20 mA per LED, with an appropriate current-limiting resistor.

-Breadboard: No independent operating voltage, current, or power rating for the assembled circuit; follow the breadboard manufacturer's limits.

-Vibration motor (alert): Will be powered on 5V.

-LCD/OLED display: Powered on 5V.

-Jumper wires: No independent operating voltage or power rating; current capacity depends on wire thickness and connections.

-M&Ms or other candy (demonstration): Not an electrical component; electrical specifications do not apply. Candy will be used only as a demonstration prop.

-Independent reference clock: Battery-powered or USB-powered, depending on the device; electrical specifications depend on the model.

### Installation & Setup
1. Clone this repository to your local machine.
2. Open `/software/[main_file].ino` in your development environment.
3. Reference `/hardware/[wiring_file]` to physically wire your components.
4. Flash the code to your microcontroller.

---

## 👥 Contributions & Project Roles
* **Thomas Hung** — To Be Determined
* **Jaeden Tan** — To Be Determined

## ⚖️ License & Intellectual Property

This project is multi-licensed to support open science fair judging while protecting future commercial rights:

* 💻 **Software Code:** Licensed under the **Apache License 2.0** (Includes explicit patent protections).
* ⚙️ **Hardware Layouts:** Licensed under the **CERN-OHL-S v2** (Strongly reciprocal open hardware license).
* 📷 **Documentation & Media:** Licensed under **CC BY-NC 4.0** (Allows sharing but strictly bans commercial cloning of graphics/text).

Please review the primary [LICENSE](./LICENSE) file in the root directory for the complete multi-license distribution architecture and full liability disclaimers.
