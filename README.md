# Wireless Dual Coreless Motor Controller & Telemetry System

## 📋 Overview

An end-to-end embedded control and telemetry platform built to drive dual high-speed coreless DC motors (up to 40,000 RPM) over Bluetooth. The project integrates bare-metal C firmware on a **Microchip PIC16F1829** MCU, a custom compact 2-layer PCB (`V0310HC`), and a real-time **Android Flight/Motion Control Application** featuring 3D IMU sensor fusion and bidirectional binary communication.

> **Repository Note:** *To protect proprietary designs, this repository provides curated and sanitized firmware/software excerpts alongside hardware schematics, PCB layouts, and oscilloscope verification media.*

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

💻 Embedded Firmware (Firmware/)

Developed in bare-metal C (MPLAB XC8) with direct register-level peripheral control and zero RTOS overhead:
• Deterministic Timing & Dual PWM:
	• Configured internal oscillator with PLL at 32 MHz ($F_{CY} = 8\text{ MHz}$).
	• 10 kHz Hardware PWM via ECCP1 and ECCP2 driven by Timer 2 ($PR2 = 199$, Prescaler $1:4$), minimizing switching losses on low-inductance coreless motors.
	• 100 µs Periodic Interrupt (Timer 4) serving as the main time-base for packet parsing, watchdog servicing, and communication timeout counters.
• FVR-Referenced Analog Telemetry:
	• Uses the internal 2.048V Fixed Voltage Reference (FVR) as ADC VREF+ so voltage and shunt measurements remain accurate despite battery sag.
	• Round-robin state machine sampling 5 analog channels: Battery Voltage (VBT), Left/Right Motor Shunt Currents (MotorVoltageL/R), On-Chip Silicon Temperature Indicator, and FVR calibration.
• Safety & Fault Tolerance:
	• Watchdog Timer (WDT): Enabled and cleared every $200\text{ ms}$ to recover from motor EMI disturbances.
	• Fail-Safe Blackout: Automatically zeros motor PWM outputs upon RF packet timeout or critical low-battery/over-current conditions.
	• UART Auto-Recovery: Interrupt Service Routine (ISR) detects and clears EUSART Overrun (OERR) and Framing (FERR) flags dynamically.
	• Automated HC-05 Driver (BT_HC05.c): Controls hardware KEY and RST pins to configure baud rate (38400 bps) via AT commands.
	• Power-Stage Abstraction: Compile-time macros (P_CHANNEL_MOSFET_IS_USED / N_CHANNEL_MOSFET_IS_USED) adapt PWM polarity across different MOSFET topologies.

📡 Binary Communication Protocol

Lightweight binary framing over UART (38400 bps) with 0xAF / 0xFA delimiters, payload length, and additive checksum verification:
• Motor Control Frame (App $\rightarrow$ MCU):
[0xAF] [0x04] [DutyL_H] [DutyL_L] [DutyR_H] [DutyR_L] [Checksum] [0xFA]
• On-Demand Telemetry Queries (App $\leftrightarrow$ MCU):
	• 'A': Full diagnostics ($V_{BAT}$, motor shunt readings, silicon temperature, total received packets, and packet error rate).
	• 'B': Battery voltage and motor shunt currents.
	• 'T': Battery voltage only.

⚙️ Hardware Design (Hardware/)

• Microcontroller: Microchip PIC16F1829 (20-pin) with ICSP programming header.
• Motor Driver Stage: Dual low-side MOSFET drivers (QL, QR) with gate resistors, current-sense shunt resistors (RSR, RSL), and RC low-pass filters.
• Power & Protection: Integrated 1S LiPo charger (U5), AMS1117-3.3 LDO regulator, resettable fuse (F1), and reverse-polarity MOSFET protection (QP).

## 📸 Hardware, UI & Verification Gallery

<table>
  <tr>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Hardware/Schematic.png" alt="Circuit Schematic" width="100%"/><br/>
      <b>1. Circuit Schematic (PIC16F1829 & Power Stage)</b>
    </td>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Hardware/Top.png" alt="PCB Top Layer" width="100%"/><br/>
      <b>2. Custom 2-Layer PCB Layout (Top View)</b>
    </td>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Hardware/Bottom.png" alt="PCB Top Layer" width="100%"/><br/>
      <b>2. Custom 2-Layer PCB Layout (Top View)</b>
    </td>
  </tr>
  <tr>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Android/Flight%20View.png" alt="Android Flight HUD" width="60%"/><br/>
      <b>3. Android Control App (IMU HUD & Telemetry)</b>
    </td>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Android/Config.png" alt="Android Flight HUD" width="60%"/><br/>
      <b>3. Android Control App (IMU HUD & Telemetry)</b>
    </td>
    <td align="center" width="30%">
      <img src="https://github.com/behzadasadiispahani/embedded-ble-motor-telemetry/blob/main/Doc/Oscilloscope%20Signal%20Integrity.png" alt="10kHz PWM Oscilloscope" width="100%"/><br/>
      <b>4. 10 kHz Hardware PWM Verification (100 µs Period)</b>
    </td>
  </tr>
</table>

📱 Android Application (Android/)

• IMU Sensor Fusion: Computes 3D rotation matrices (Pitch, Roll, Azimuth) from accelerometer/gyroscope data to render an aviation HUD (Artificial Horizon & Compass) and differential thrust mixing.
• Safety & Control Modes: Long-press arming (OnLongClickListener) with haptic feedback, ACL Bluetooth monitoring (BroadcastReceiver), and configurable throttle/tilt profiles (Beginner, Intermediate, Pre-Advanced).

🧪 Verification & Media (Doc)

1. Oscilloscope Signal Integrity: Verified 10 kHz PWM period ($100\ \mu\text{s}$) and duty-cycle linearity across 0%–100% throttle inputs on a UNI-T UTD2102CEX 100MHz Digital Storage Oscilloscope.
2. Closed-Loop Rig Testing: Validated wireless differential thrust, IMU tilt response, and fail-safe shutdown on a dual-propeller test rig.

---
https://github.com/user-attachments/assets/5362ef8d-a097-4835-ac67-a8e11d6838ce
---
https://github.com/user-attachments/assets/76b6e6bf-a10c-4a06-81cc-e4d71a3b6d9b
---






