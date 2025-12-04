# CH32-HID-Proxy (Project Hide)

**CH32-HID-Proxy** is an open-source firmware project for the WCH CH32V307 RISC-V microcontroller. It functions as a hardware USB HID bridge/proxy, capable of intercepting, modifying, and injecting USB Keyboard and Mouse data.

## Overview

This project utilizes the dual USB capabilities of the CH32V307:
1.  **USBHS (High-Speed) Host:** Connects to physical USB peripherals (Keyboard/Mouse).
2.  **USBFS (Full-Speed) Device:** Connects to the PC, emulating a standard Composite Keyboard and Mouse.

This architecture allows the device to act as a "Man-in-the-Middle" for input devices, enabling features like:
*   **Signal Passthrough:** Forwarding inputs from physical devices to the PC with low latency.
*   **Input Injection:** Simulating keystrokes or mouse movements via external commands (e.g., UART).
*   **Hardware Macros:** programmable input sequences.

## Project Structure

The repository is divided into two main sub-projects (based on MounRiver Studio workspaces):

*   **`USBHS_HOST_KM/`**: Firmware for the USB High-Speed Host controller. Handles enumeration and polling of physical keyboards and mice. Includes logic for passing data to the device interface.
*   **`USBFS_DEVICE_CompositeKM/`**: Firmware for the USB Full-Speed Device interface. Handles communication with the host PC, appearing as a standard HID device. Also includes UART-based input injection (mapped to 'W', 'A', 'S', 'D').

## Hardware Requirements

*   **Microcontroller:** WCH CH32V307 (RISC-V).
*   **Development Board:** A board with access to both USB interfaces (USBHS and USBFS).
    *   *Note:* USBHS requires an external PHY on some variants, but the CH32V307 has an on-chip PHY for USBHS.

## Features

*   **Composite Device Emulation:** Simulates a standard Keyboard and Mouse combo.
*   **Host Enumeration:** Supports standard USB keyboards and mice connected to the microcontroller.
*   **UART Control:** (In `USBFS_DEVICE_CompositeKM`) Allows simulating keystrokes via USART2 (115200 baud).
    *   `W` -> 0x1A
    *   `A` -> 0x04
    *   `S` -> 0x16
    *   `D` -> 0x07

## Development Environment

*   **IDE:** MounRiver Studio (MRS).
*   **Toolchain:** RISC-V GCC (bundled with MRS).

## Getting Started

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/yourusername/ch32-hid-proxy.git
    ```
2.  **Open in MounRiver Studio:**
    *   Import the projects from the respective directories.
3.  **Build & Flash:**
    *   Compile and flash the firmware to your CH32V307 board. Ensure you select the correct startup file and linker script for your specific chip variant.

## License

This project uses the WCH Standard Peripheral Library. Please refer to the file headers for copyright information (Nanjing Qinheng Microelectronics Co., Ltd.).

---
*Disclaimer: This tool is for educational and development purposes only.*
