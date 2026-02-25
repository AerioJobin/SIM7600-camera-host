# Arducam Mega + LILYGO T-SIM7000G Local Web Server

This project integrates the **Arducam Mega 3MP (10th Anniversary Edition)** with the **LILYGO T-SIM7000G** (ESP32 + NB-IoT/Cat-M/GPS) to create a standalone Wi-Fi web server. It allows users to trigger image captures and view them directly in a browser over a local Access Point created by the ESP32.

---

## 🚀 Features

* **Arducam Mega 3MP Integration:** High-efficiency SPI image capture using the modern `takePicture` API.
* **Standalone Wi-Fi AP:** The ESP32 hosts its own network (**SSID: `Aerio4048`**) — no external router or internet required.
* **Direct JPEG Streaming:** Images are served as `image/jpeg` directly from the camera’s internal SPI buffer to the browser.
* **Low-Power Ready:** Built on the T-SIM7000G platform, designed for field deployment and future NB-IoT/LTE-M integration.

---

## 🛠 Hardware Overview

### Pin Mapping (VSPI Bus)
The T-SIM7000G shares its SPI bus with the onboard modem and SD card slot. The following configuration is optimized for the **VSPI** interface:

| Arducam Pin | T-SIM7000G GPIO | Function |
| :--- | :--- | :--- |
| **CS** | **GPIO 5** | Chip Select |
| **MOSI** | **GPIO 23** | SPI Master Out |
| **MISO** | **GPIO 19** | SPI Master In |
| **SCK** | **GPIO 18** | SPI Clock |
| **VCC** | **5V / VBUS** | Primary Power |
| **GND** | **GND** | Ground |

> [!IMPORTANT]
> **Power Stability:** The T-SIM7000G can experience power dips during Wi-Fi transmission. It is recommended to use a **3.7V LiPo battery** in conjunction with USB-C power for maximum stability.

---

## 📂 Project Structure

| File | Purpose |
| :--- | :--- |
| `webserver.ino` | Main sketch: Wi-Fi AP setup, HTTP endpoints, and HTML UI. |
| `ArducamLink.cpp` | Camera initialization, `takePicture` logic, and buffer streaming. |
| `ArducamLink.h` | SPI interface declarations and Arducam Mega constants. |
| `ArducamUart.h` | Serial debugging utilities for monitoring handshake and status. |

---

## ⚙️ Installation & Setup

### 1. Clone the Repository
```bash
git clone [https://github.com/AerioJobin/SIM7000G-camera-host.git](https://github.com/AerioJobin/SIM7000G-camera-host.git)
cd SIM7000G-camera-host

