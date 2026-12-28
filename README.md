# Wireless Dual Coreless Motor Controller & Telemetry System (PIC16F1829 / Android / Bluetooth)

[![MCU](https://shields.io)]()
[![Language](https://shields.io)]()
[![App](https://shields.io)]()
[![PWM](https://shields.io)]()
[![Hardware](https://shields.io)]()

## 📋 Overview
An end-to-end, safety-critical embedded control system designed to drive and monitor dual high-speed coreless DC motors (up to 40,000 RPM) wirelessly via Bluetooth. The architecture combines bare-metal C firmware on a **Microchip PIC16F1829** microcontroller, a custom compact 2-layer PCB (`V0310HC`), and a real-time **Android Flight/Motion Control Application** featuring IMU sensor fusion and bidirectional binary telemetry.

> **Repository Disclaimer:** *To respect intellectual property and proprietary constraints, this repository contains curated and sanitized firmware/software excerpts alongside hardware schematics, PCB layouts, and oscilloscope verification media demonstrating the core system engineering.*

---

## 🏗 System Architecture

```text
+-----------------------------------+          Bluetooth SPP (38400 bps)         +-----------------------------------+
|        Android Application        | <========================================> |      Custom Control Board         |
|          (Java / Android)         |      Custom Binary Framing (0xAF..0xFA)    |       (PIC16F1829 / V0310HC)      |
|                                   |                                            |                                   |
| - 3D IMU Rotation Matrix (Euler)  |  TX: [0xAF | LEN | PWM_L | PWM_R | CHK | FA] | - 32 MHz Clock (INTOSC + PLL)     |
| - Artificial Horizon & Compass    |  RX: [0xAF | LEN | Vbat | Im_L/R | Temp | FA]| - Dual 10 kHz Hardware PWM (ECCP) |
| - Configurable Throttle Profiles  |                                            | - 100 µs System Tick (Timer 4)    |
| - Haptic Arming & Fail-Safe       |                                            | - FVR-Referenced 10-bit ADC       |
+-----------------------------------+                                            +-----------------------------------+
```


💻 Embedded Firmware Highlights (PIC16F1829 Bare-Metal C)

Written in C (MPLAB XC8) with direct register-level peripheral configuration and zero RTOS overhead:
• Deterministic Timing & Dual PWM Generation:
	• System clock configured at 32 MHz (INTOSC + PLL, $F_{CY} = 8\text{ MHz}$).
	• 10 kHz Hardware PWM generated via ECCP1 and ECCP2 driven by Timer 2 ($PR2 = 199$, Prescaler $1:4$), providing smooth, low-loss speed control for low-inductance coreless motors.
	• 100 µs Periodic Interrupt (Timer 4) acting as the deterministic system time-base for packet parsing, watchdog servicing, and communication timeout tracking.
• Precision Analog Sensing & Telemetry (ADC + FVR):
	• Uses the internal 2.048V Fixed Voltage Reference (FVR) as ADC VREF+ to ensure accurate voltage and current measurements independent of battery voltage sag.
	• Round-robin state machine sampling 5 channels: Battery Voltage (VBT), Left/Right Motor Shunt Currents (MotorVoltageL/R), On-Chip Silicon Temperature Indicator, and FVR calibration.
• Fault Tolerance & Safety Mechanisms:
	• Hardware Watchdog Timer (WDT): Enabled and serviced every $200\text{ ms}$ to recover from EMI-induced execution hangs.
	• Fail-Safe Blackout Mode: Automatically shuts down motor PWM outputs if valid RF packets cease for a defined timeout window or upon critical low-battery/over-current thresholds.
	• UART Error Auto-Recovery: Interrupt Service Routine (ISR) actively detects and clears EUSART Overrun (OERR) and Framing (FERR) errors on the fly.
	• Automated Bluetooth Configuration: Includes an AT-command driver (BT_HC05.c) controlling hardware KEY and RST lines to programmatically configure baud rate (38400 bps) and operating modes.
• Hardware Abstraction: Compile-time conditional directives (P_CHANNEL_MOSFET_IS_USED / N_CHANNEL_MOSFET_IS_USED) to invert PWM duty-cycle logic seamlessly across different power-stage topologies.

📡 Bidirectional Binary Communication Protocol

A lightweight, deterministic binary framing protocol over UART (38400 bps) with start/end delimiters (0xAF / 0xFA), payload length byte, and additive checksum validation:
• Motor Control Frame (App $\rightarrow$ MCU):
[0xAF] [0x04] [DutyL_H] [DutyL_L] [DutyR_H] [DutyR_L] [Checksum] [0xFA]
• On-Demand Telemetry Queries (App $\leftrightarrow$ MCU):
Supports single-character telemetry requests ('A': Full diagnostics including $V_{BAT}$, motor shunt readings, silicon temperature, total packet count, and packet error rate; 'B': Battery & motors; 'T': Battery only).

⚙️ Hardware Specifications (PCB V0310HC)

• MCU: Microchip PIC16F1829 (20-pin) with In-Circuit Serial Programming (ICSP) interface.
• Power Stage: Dual low-side N-Channel MOSFET drivers (QL, QR) with gate resistors and low-side current-sense shunt resistors (RSR, RSL) + RC low-pass filters.
• Power & Protection: On-board 1S LiPo charger (U5), AMS1117-3.3 LDO regulator, resettable fuse (F1), and reverse-polarity MOSFET protection (QP).

📱 Android Control Application (Java)

• IMU Sensor Fusion: Computes 3D rotation matrices (Pitch, Roll, Azimuth) from phone accelerometer/gyroscope sensors to drive an aviation-style HUD (Artificial Horizon & Compass) and differential thrust mixing.
• Operational Safety: Requires a deliberate long-press (OnLongClickListener) with haptic vibration feedback to arm/disarm motors, monitors ACL Bluetooth state via BroadcastReceiver, and enforces configurable flight/control limits (Beginner, Intermediate, Pre-Advanced).

🧪 Verification & Testing

1. Oscilloscope Signal Verification: Validated 10 kHz PWM period ($100\ \mu\text{s}$) and duty-cycle linearity across 0%–100% throttle inputs using a UNI-T UTD2102CEX 100MHz Digital Storage Oscilloscope.
2. Closed-Loop Rig Testing: Verified wireless differential motor thrust, IMU tilt responsiveness, and fail-safe shutdown on a dual-propeller test platform.

