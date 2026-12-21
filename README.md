# Cybersecurity : CSN150 — Final Project

## Name of Project

ESP32 Wi-Fi Security Auditor

## Project Overview

The ESP32 Wi-Fi Security Auditor is a small hardware tool that scans the Wi-Fi networks around it and flags which ones are risky to connect to. It performs wireless network monitoring and rogue access point detection.It only listens to signals that routers already broadcast and never connects to or attacks any network. Results are shown on a color coded web page (viewed from a phone) and printed to the Serial Monitor.

## Resources

* ESP32-CAM (AI Thinker) board + ESP32-CAM-MB programmer
* USB cable, MacBook, Arduino IDE 2.3.x
* ESP32 board package (Espressif) + the WiFi and WebServer libraries
* Builds on my earlier WiFiScan, Access Point, and Hello Server labs

## How It Works

1. **Scan** — the ESP32 scans nearby Wi-Fi networks and records each network's name (SSID), signal strength (RSSI), channel, and security type.
2. **Check** — it applies security rules: open or WEP networks are **DANGER (red)**, WPA2/WPA3 are **SAFE (green)**, and two networks with the same name but different security are flagged as a **possible evil twin (yellow)**.
3. **Report** — the ESP32 hosts its own Wi-Fi access point and serves a color-coded results page at `192.168.4.1`, and also prints the audit to the Serial Monitor.

## Step-by-Step Setup

1. Installed Arduino IDE and the ESP32 board package (Boards Manager URL: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`).
2. Selected **AI Thinker ESP32-CAM** as the board and the correct serial port.
3. Pasted the auditor sketch (`esp32_wifi_auditor.ino`) and uploaded it to the board.
4. Opened the Serial Monitor at **115200 baud** to see the audit report.
5. On a phone, joined the ESP32's Wi-Fi network (`ESP32-Auditor-Ishmael`) and opened `192.168.4.1` to view the color-coded table.

## Troubleshooting Notes & Challenges

**Mac's browser couldn't reach the ESP32.** Chrome on macOS blocks connections to local devices, so the page timed out on the Mac. *Fix:* viewed the page from my phone instead, which connected to the ESP32's access point and loaded it reliably.

**Everything nearby showed SAFE.** All networks in range used WPA2/WPA3, so nothing flagged red at first. *Fix / note:* the DANGER rule triggers on open or WEP networks; near public or open Wi-Fi the tool flags those in red.

**2.4 GHz only.** The ESP32 cannot see 5 GHz networks, so the audit covers 2.4 GHz networks only. A known hardware limit of the chip.

**Access point + scanning together.** Scanning while also hosting the access point can briefly interrupt the page. *Fix:* the sketch rescans every 15 seconds and the page auto-refreshes, so results stay current.

## Final Report

The ESP32 Wi-Fi Security Auditor works. It scanned the networks around me, correctly labeled every WPA2/WPA3 network as SAFE, and displayed them on a clean color-coded web page served from the device itself at `192.168.4.1`, as well as in the Serial Monitor. Open or WEP networks would be flagged red as DANGER, and duplicate network
