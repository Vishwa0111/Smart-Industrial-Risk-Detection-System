# 🏭 Smart Industrial Risk Detection and Emergency Alert System

![Embedded C](https://img.shields.io/badge/Language-Embedded%20C-blue)
![ARM7](https://img.shields.io/badge/Architecture-ARM7-orange)
![LPC2129](https://img.shields.io/badge/Microcontroller-LPC2129-green)

## 📌 Project Overview

The Smart Industrial Risk Detection and Emergency Alert System is an ARM7-based embedded system designed to monitor potentially hazardous conditions in industrial environments.

The system uses the LPC2129 microcontroller to monitor temperature, gas leakage, flame and abnormal vibration. It processes sensor data and generates warning messages through UART communication and visual alerts using LEDs.

## 🎯 Project Objectives

- Monitor multiple industrial environmental parameters.
- Detect abnormal temperature, smoke, flame and vibration.
- Implement periodic sensor monitoring using timer interrupts.
- Provide visual warning indications through LEDs.
- Display sensor readings and warning messages through UART.
- Develop a modular, register-level embedded application.

## ✨ Key Features

- Multi-sensor monitoring
- Register-level Embedded C programming
- Interrupt-driven sensor scheduling
- 10-bit ADC data acquisition
- Temperature averaging using 30 samples
- Threshold-based hazard detection
- UART serial communication
- LED-based emergency indication
- Modular peripheral driver implementation

## 🛠️ Hardware Components

| Component | Purpose |
|---|---|
| LPC2129 ARM7 | Main microcontroller |
| LM35 | Temperature measurement |
| MQ2 | Gas and smoke detection |
| Flame Sensor | Flame detection |
| Vibration Sensor | Abnormal vibration detection |
| LEDs | Visual warning indication |
| UART-to-USB Interface | Serial monitoring |
| Power Supply | System power |

## 💻 Software and Technologies

- Embedded C
- ARM7TDMI-S Architecture
- Keil µVision IDE
- ADC
- GPIO
- UART
- Timer Interrupts
- Vectored Interrupt Controller (VIC)
- Git and GitHub

## 📐 System Block Diagram

```text
 LM35 Sensor -----------┐
                        │
 MQ2 Sensor ------------┤ ADC
                        │
                        ▼
                 +-------------+
 Flame Sensor -->|             |
                 |   LPC2129   |
 Vibration ----->|    ARM7     |
 Sensor          |             |
                 +------+------+
                        |
                Threshold Checking
                        |
              +---------+---------+
              |                   |
              ▼                   ▼
        LED Indicators       UART Terminal

        Timer1 Interrupt
               |
               └── Periodic Sensor Scheduling
```

## 🔌 Hardware Interfacing

| Peripheral | Interface |
|---|---|
| LM35 | ADC Channel 1 |
| MQ2 | ADC Channel 2 |
| Flame Sensor | P0.10 |
| Vibration Sensor | P0.11 |
| LED Indicators | P0.4 – P0.7 |
| UART0 TX | P0.0 |
| UART0 RX | P0.1 |
| Timer1 | Match Interrupt |

## ⚙️ Working Principle

1. Initialize ADC, UART0, GPIO and Timer1.
2. Timer1 generates periodic interrupts.
3. The interrupt service routine sets sensor-specific software flags.
4. The main program checks the flags and reads the corresponding sensors.
5. Analog sensor values are acquired through ADC.
6. Digital sensor states are acquired through GPIO.
7. Sensor values are compared with configured thresholds.
8. When an abnormal condition is detected, an LED is activated and a warning message is transmitted through UART0.

## 🚨 Hazard Detection Conditions

| Parameter | Alert Condition |
|---|---|
| Temperature | Above 50°C |
| Gas / Smoke | ADC value above 200 |
| Flame | Digital input LOW |
| Vibration | Digital input HIGH |

The MQ2 threshold is configurable and requires calibration for the actual operating environment.

## 📊 Temperature Calculation

The LM35 sensor produces approximately 10 mV per degree Celsius.

```text
Voltage = (ADC Value × 3.3) / 1023

Temperature = Voltage × 100

Average Temperature = Sum of 30 Samples / 30
```

The average temperature is compared with the configured threshold to detect overheating.

## ⏱️ Timer1 Interrupt

Timer1 is used to schedule periodic sensor monitoring.

The interrupt service routine updates software flags, allowing the main application to perform sensor operations without depending entirely on blocking delays.

This demonstrates interrupt-driven embedded system design.

## 📡 UART Configuration

| Parameter | Configuration |
|---|---|
| Peripheral | UART0 |
| Baud Rate | 9600 |
| Data Bits | 8 |
| Stop Bits | 1 |
| Parity | None |

### Example Serial Output

```text
SMART INDUSTRIAL RISK DETECTION SYSTEM

Temperature Normal
MQ2 Value : 125
Smoke NOT Detected
Flame Not Detected
Vibration Not Detected
```

### Example Warning Output

```text
Alert! Temperature Exceeds
Smoke Detected
Flame Detected
Vibration Detected
```

## 📂 Project Structure

```text
Smart-Industrial-Risk-Detection-System/
│
├── main.c
├── adc_driver.c
├── uart_driver.c
├── timer_intr.c
├── header.h
├── .gitignore
└── README.md
```

| File | Description |
|---|---|
| main.c | Main application and sensor monitoring logic |
| adc_driver.c | ADC initialization and conversion functions |
| uart_driver.c | UART initialization and communication functions |
| timer_intr.c | Timer1 configuration and interrupt handling |
| header.h | Function declarations |
| .gitignore | Excludes unnecessary temporary files |

## 🚀 Getting Started

Clone the repository:

```bash
git clone https://github.com/Vishwa0111/Smart-Industrial-Risk-Detection-System.git
```

1. Open Keil µVision.
2. Create a project targeting LPC2129.
3. Add the source and header files.
4. Configure the target and build settings.
5. Build and flash the program onto the microcontroller.
6. Connect the sensors and LED indicators.
7. Open a serial terminal configured at 9600 baud.
8. Monitor sensor readings and warning messages.

## 🏭 Applications

- Industrial environmental monitoring
- Factory safety monitoring
- Equipment overheating detection
- Gas and smoke monitoring
- Fire detection prototypes
- Machinery vibration monitoring

## 🧠 Skills Demonstrated

- Embedded C Programming
- ARM7 Microcontroller Programming
- Register-Level Programming
- Peripheral Driver Development
- Hardware and Software Interfacing
- Interrupt Handling
- Sensor Data Acquisition
- Serial Communication
- Modular Firmware Development

## 🔮 Future Enhancements

- GSM-based emergency notifications
- IoT-based remote monitoring
- Buzzer-based audible alerts
- LCD display integration
- Sensor data logging
- Wireless communication
- Automatic emergency shutdown integration

## ⚠️ Project Status

This project is an educational embedded system prototype. Sensor calibration, LED mapping, timing verification and hardware validation are required before practical deployment. It is not a certified industrial safety system.

## 👨‍💻 Author

**Vishwanath Hegadihal**

- Electronics and Communication Engineering Graduate
- Embedded Systems Trainee — Vector India, Bengaluru
- Aspiring Embedded Software Engineer
- Passionate about Embedded C, ARM microcontrollers and firmware development

**GitHub:** [Vishwa0111](https://github.com/Vishwa0111)

This repository documents my embedded systems project experience and demonstrates my understanding of microcontroller programming, peripheral drivers, sensor interfacing and interrupt-driven firmware development.

---

⭐ If you find this project useful, consider giving the repository a star!

