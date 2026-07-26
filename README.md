# GPS Time Synchronization

<p align="center">
  <img src="Hardware Implementation/1.jpg" alt="GPS Time Synchronization Hardware" width="750">
</p>

<p align="center">
A GPS Time Synchronization project implemented for multiple AVR microcontrollers.
</p>

---

## Overview

This project demonstrates GPS-based time synchronization on multiple AVR microcontrollers using UART communication.

The firmware receives NMEA sentences from a GPS receiver, extracts the UTC time, and synchronizes the microcontroller's internal clock.

Three AVR platforms are supported:

- ATmega16A
- ATmega32
- ATmega328P

Each implementation includes both the source code and a Proteus simulation.

---

# Project Structure

```text
GPS-Time-Synchronization/
│
├── ATmega16A/
│   ├── Code/
│   └── Proteus/
│
├── ATmega16A - Simulation/
│   ├── Code/
│   └── Proteus/
│
├── ATmega32/
│   ├── Code/
│   └── Proteus/
│
├── ATmega328P/
│   ├── Code/
│   └── Proteus/
│
├── Hardware Implementation/
│   ├── 1.jpg
│   ├── 2.jpg
│   ├── 3.jpg
│   ├── 4.mp4
│   └── Implementation_Report.pdf
│
├── Microcontroller_Project_Report.pdf
│
└── uploadedToRealATMEGA16A.hex
```

---

# Folder Description

## ATmega16A

Implementation for the ATmega16A microcontroller.

- **Code** – Firmware source code
- **Proteus** – Proteus simulation project

---

## ATmega16A - Simulation

Simulation-only version for systems without a physical GPS module.

This version includes:

- **Code**
- **Proteus**

Instead of connecting a real GPS receiver, predefined NMEA sentences are transmitted from the microcontroller's UART TX pin and looped back to the RX pin, allowing the firmware to be tested exactly as if real GPS data were being received.

---

## ATmega32

Implementation for the ATmega32 microcontroller.

- **Code**
- **Proteus**

---

## ATmega328P

Implementation for the ATmega328P microcontroller.

- **Code**
- **Proteus**

---

## Hardware Implementation

Contains the hardware design files and project documentation, including:

- Hardware photographs
- Circuit implementation
- Wiring information
- Assembly documentation

---

## Microcontroller_Project_Report.pdf

Complete documentation of the project, including hardware and software implementation.

---

## uploadedToRealATMEGA16A.hex

Compiled firmware programmed and verified on a real ATmega16A.

---

# Features

- GPS UART communication
- NMEA sentence parsing
- UTC time extraction
- Time synchronization
- Multi-platform AVR support
- Proteus simulation
- Hardware implementation

---

# Development Tools

- Microchip Studio / Atmel Studio
- Proteus Design Suite

---

# Hardware

- GPS Module (UART)
- ATmega16A
- ATmega32
- ATmega328P

---

# License

This project is intended for educational and research purposes.