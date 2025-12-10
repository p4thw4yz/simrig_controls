# Sim Racing Button Box & Steering Wheel Controls

This project is a collection of Arduino, Python, and other scripts designed to create custom button boxes and additional steering wheel controls for sim racing setups.

## Project Overview

The primary goal of this project is to provide a flexible and customizable solution for sim racers who want to build their own input devices. This repository currently serves as a **proof-of-concept (PoC)**, demonstrating the core functionality of reading physical button inputs from an Arduino and translating them into usable controls via a Python script.

## Current State (Proof of Concept)

At present, the project showcases a basic working model:
*   **Arduino Sketch:** `device_sketch.ino` reads input from physical buttons/switches connected to an Arduino board.
*   **Python Script:** `serial_test_script.py` listens to the serial output from the Arduino and registers these inputs, effectively converting physical button presses into digital signals that can be used in sim racing titles.

This initial setup confirms the viability of the approach using serial communication.

## Future Plans & Enhancements

The next step is to move beyond serial communication and create a true plug-and-play solution.
*   **Plug-and-Play Functionality:** Utilize Arduino Micro Pros for direct USB HID (Human Interface Device) emulation, eliminating the need for a separate Python script.
*   **Expanded Control Options:** Incorporate additional steering wheel controls, rotary encoders, and analog inputs.
*   **Improved Modularity:** Design the system to be highly modular, allowing users to easily customize and expand their button boxes.

## Technologies Used

*   **Arduino:** For reading physical inputs and serial communication.
*   **Python:** For interpreting serial data and interfacing with the operating system.
*   **Serial Communication:** The bridge between the Arduino and the host computer.

## Hardware Setup (Current PoC)

For the current proof-of-concept, buttons are typically wired between an Arduino digital pin and ground, utilizing the Arduino's internal pull-up resistors.

**Basic Button Wiring:**
1.  Connect one leg of a momentary push-button to an Arduino digital pin (e.g., D2, D3, etc.).
2.  Connect the other leg of the button to `GND` (Ground) on the Arduino.
3.  In `device_sketch.ino`, ensure the corresponding pin is configured with `pinMode(pin, INPUT_PULLUP);`.

**Analog Dial (Potentiometer) Wiring:**
1.  Connect one outer leg of the potentiometer to `5V` (or `3.3V`).
2.  Connect the other outer leg to `GND`.
3.  Connect the middle leg (wiper) to an Arduino analog input pin (e.g., `A0`, `A1`).
4.  In `device_sketch.ino`, read the value using `analogRead(analogPin);`.

## Getting Started (Current PoC)

To get the current proof-of-concept running:
1.  **Upload `device_sketch.ino`** to your Arduino board.
2.  **Connect your Arduino** to your computer via USB.
3.  **Run `serial_test_script.py`** after configuring the correct serial port.
4.  Observe the script's output to verify button presses are being registered.