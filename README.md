# Arducam Mega + LILYGO T-SIM7600G Local Web Server

This project integrates the Arducam Mega 3 MP (10th Anniversary Edition) with the LILYGO T‑SIM7600G ESP32-based development board to create a standalone Wi‑Fi web server that streams captured images to any browser-enabled device over a local access point.

## Features

- Uses Arducam Mega 3MP (10th Anniversary Edition) over SPI with the T-SIM7600G board.
- Runs a local Wi‑Fi Access Point hosted by the ESP32 (no external router or PC host needed).
- Serves a simple web page where users can trigger a capture and view the latest frame as `image/jpeg`.

## Hardware Overview

- Board: LILYGO T-SIM7600G (ESP32 + LTE modem).
- Camera: Arducam Mega 3 MP 10th Anniversary Edition.
- Bus: VSPI.  
  - SCK: GPIO 18  
  - MISO: GPIO 19  
  - MOSI: GPIO 23  
  - CS: GPIO 5  
- Power: 5 V VBUS rail used to keep the system stable during wireless transmission.

## Firmware and Libraries

The firmware is based on the Arducam Mega library and adapted for the 10th Anniversary hardware variant.

Key points:

- Uses the modern `takePicture` API instead of legacy `setImageDetail` calls.
- Selects resolutions via constants such as `CAM_IMAGE_MODE_320X320` defined in the Arducam library headers.
- Streams the captured frame byte‑by‑byte from the camera's internal SPI buffer directly to the HTTP client as JPEG.

Main files in this repository:

- `webserver.ino` – ESP32 Wi‑Fi AP setup, HTTP server, and request handlers.  
- `ArducamLink.cpp` / `ArducamLink.h` – Camera control and SPI transaction helpers.  
- `ArducamUart.h` – Optional UART utilities for debugging or command/control.  

## How It Works

1. **Hardware interfacing**  
   The Arducam Mega is connected to the ESP32 via the VSPI bus, taking into account the dedicated pins used by the LTE modem and SD card on the T-SIM7600G.

2. **Local web host**  
   - The ESP32 configures itself as a Wi‑Fi Access Point with SSID `Aerio4048`.
   - A lightweight HTTP server listens for `GET` requests on `/` and `/capture` (see `webserver.ino`).  
   - When a capture is requested, a frame is fetched from the Arducam and streamed back with MIME type `image/jpeg`.

## Getting Started

### 1. Clone this repository

```bash
git clone https://github.com/AerioJobin/SIM7600-camera-host.git
cd SIM7600-camera-host
```

### 2. Open the sketch

- Open `webserver.ino` in Arduino IDE or PlatformIO.  
- Install the required board support for ESP32 and the Arducam Mega library (10th Anniversary edition compatible).  

### 3. Configure (optional)

- Adjust SPI pin mapping if your T-SIM7600G revision differs.  
- Change Wi‑Fi SSID/password in the sketch if desired.  

### 4. Upload

- Select the correct ESP32 board and serial port.  
- Compile and upload `webserver.ino` to the T-SIM7600G board.  

## Usage

1. Power the board via USB or an appropriate 5 V source.  
2. On your phone or laptop, connect to the Wi‑Fi network `Aerio4048`.
3. Open a browser and go to `http://192.168.4.1/`.
4. Press the "Capture" button on the page to trigger a fresh frame capture from the camera; the JPEG image should update with the latest frame.

## Project Structure

| File            | Purpose                                                      |
|-----------------|--------------------------------------------------------------|
| `webserver.ino` | Main sketch, Wi‑Fi AP setup, HTTP endpoints, HTML UI.       |
| `ArducamLink.h` | Camera interface declarations and configuration.            |
| `ArducamLink.cpp` | Camera initialization, `takePicture`, SPI buffer streaming. |
| `ArducamUart.h` | UART helpers (logging / debugging over serial).             |

## Roadmap

Planned or possible improvements:

- Add support for multiple resolutions and dynamic switching from the web UI.  
- Add basic stats endpoint (FPS, capture timing, buffer size) for debugging.  
- Integrate the SIM7600G LTE modem for pushing images to a remote server or cloud storage.  
- Improve the web UI with auto-refresh and basic gallery/history of last N frames.  

## License

MIT License – See `LICENSE` file for details.

Copyright (c) 2026 AerioJobin

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

## Contributing

Feel free to fork, submit issues, or send pull requests. All contributions are welcome!

## Contact

For questions or feedback, reach out via GitHub Issues or connect on LinkedIn: [in/aeriojobinmomin](https://linkedin.com/in/aeriojobinmomin)
