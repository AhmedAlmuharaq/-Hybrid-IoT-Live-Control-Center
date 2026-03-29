<div align="center">

# Hybrid IoT Live Control Center

[![MQTT](https://img.shields.io/badge/MQTT-Mosquitto-660066?style=for-the-badge&logo=eclipsemosquitto&logoColor=white)](https://mosquitto.org/)
[![Node-RED](https://img.shields.io/badge/Node--RED-Automation-8F0000?style=for-the-badge&logo=nodered&logoColor=white)](https://nodered.org/)
[![InfluxDB](https://img.shields.io/badge/InfluxDB-1.8-22ADF6?style=for-the-badge&logo=influxdb&logoColor=white)](https://www.influxdata.com/)
[![Grafana](https://img.shields.io/badge/Grafana-Dashboard-F46800?style=for-the-badge&logo=grafana&logoColor=white)](https://grafana.com/)
[![Docker](https://img.shields.io/badge/Docker-Compose-2496ED?style=for-the-badge&logo=docker&logoColor=white)](https://www.docker.com/)

**M1 IoT · LAS (Large-scale Autonomous Systems)**
**Université Marie et Louis Pasteur, Montbéliard · 2024–2025**

[👤 GitHub Profile](https://github.com/AhmedAlmuharaq)

</div>

---

## Overview

A **production-grade IoT monitoring and control platform** built on a fully containerised microservices stack. Real sensor data from an ESP32 and an Arduino Nano 33 IoT is routed through an MQTT broker, processed by Node-RED automation flows, stored in InfluxDB, visualised in Grafana, and accessible live via a custom cyberpunk-themed web dashboard over WebSockets — all running in Docker.

---

## System Architecture

<div align="center">

![System Architecture](images/architecture.png)

</div>

### Data Flow

```
ESP32 (DHT22 + Actuators)  ──┐
Arduino Nano 33 IoT (IMU)  ──┤──► MQTT Broker (Mosquitto) ──► Node-RED ──► InfluxDB ──► Grafana
Simulator (JS)             ──┘                                    │
                                                                   └──► Web Dashboard (WebSockets)
```

---

## Docker Services

<div align="center">

![Docker Containers](images/docker.png)

</div>

| Service | Image | Port | Role |
|---------|-------|------|------|
| **mosquitto** | eclipse-mosquitto | 1883 / 9001 | MQTT broker + WebSocket bridge |
| **influxdb** | influxdb:1.8 | 8086 | Time-series data storage |
| **grafana** | grafana/grafana | 3000 | Visualisation dashboards |
| **node-red** | nodered/node-red | 1880 | Flow automation & InfluxDB writer |
| **simulator** | node:18 | — | Realistic sensor data generator |

```bash
# Start all services
docker compose up -d

# View logs
docker compose logs -f

# Stop
docker compose down
```

---

## Hardware

### ESP32 — Environmental Monitoring & Actuators

| Sensor / Actuator | GPIO | MQTT Topic | Direction |
|-------------------|------|-----------|-----------|
| DHT22 Temperature | — | `esp32/temp` | Publish |
| DHT22 Humidity | — | `esp32/humidity` | Publish |
| Fan | 18 | `act/fan` | Subscribe |
| LED Light | 2 | `act/led` | Subscribe |
| Alarm Buzzer | 15 | `act/alarm` | Subscribe |

### Arduino Nano 33 IoT — Machine Vibration (IMU)

| Sensor | Output | MQTT Topic | Rate |
|--------|--------|-----------|------|
| LSM6DS3 IMU (3-axis) | `{"x":…,"y":…,"z":…}` | `nano33/accel` | 500 ms |

Used for **predictive maintenance** — detecting abnormal machine vibration before failure.

---

## Node-RED Automation Flows

<div align="center">

![Node-RED Flows](images/node-red-flow.png)

</div>

All sensor topics are merged into a single flow record, then:
1. Written to **InfluxDB** (SmartBucket)
2. Processed by **automation rules** to control actuators

### Automation Rules

<div align="center">

![Automation Rules](images/automation-rules.png)

</div>

| Condition | Action | Logic |
|-----------|--------|-------|
| CO₂ > 1000 ppm | Fan **ON** | Hysteresis |
| CO₂ < 800 ppm | Fan **OFF** | Hysteresis |
| Light < 200 lux | LED **ON** | Visibility |
| Panic == 1 | Alarm **ON** | Critical |
| Water == 1 | Alarm **ON** | Critical |

---

## Grafana Dashboard

<div align="center">

![Grafana Dashboard](images/grafana.png)

</div>

Panels include: humidity time-series, temperature trend, CO₂ (ppm), light intensity, noise level (dB), water leak status, door status, and live accelerometer Z-axis.

---

## Web Dashboard (Real-Time)

<div align="center">

![Web Dashboard](images/web-dashboard.png)

</div>

A single-file HTML/JS dashboard connecting directly to Mosquitto over **MQTT WebSockets (port 9001)**.

### Features

| Section | Content |
|---------|---------|
| **Environment** | Temperature, Humidity, CO₂ radial chart, Noise level |
| **Security** | Water leak status, Door status |
| **Actuator Controls** | Fan toggle, Light toggle |
| **IMU Motion** | 3-axis live chart (X, Y, Z acceleration) |
| **System Log** | Timestamped event log with rate limiting |

### Subscribed MQTT Topics

```
esp32/temp · esp32/humidity · sim/co2 · sim/light · sim/noise
sim/water · sim/door · sim/panic · nano33/accel
```

### Published MQTT Commands

```
act/fan · act/led · act/alarm
```

---

## Data Simulator

`simulator/sim.js` generates realistic sensor data every 3 seconds without physical hardware:

| Topic | Range | Notes |
|-------|-------|-------|
| `sim/light` | 100–900 lux | Random |
| `sim/co2` | 300–900 ppm | Random |
| `sim/noise` | 20–90 dB | Random |
| `sim/water` | 0 / 1 | 10% chance of leak |
| `sim/door` | open / close | 50% random |
| `sim/panic` | 0 / 1 | 5% chance |

---

## Project Structure

```
Hybrid-IoT-M1/
├── WebSockets_dashboard.html    Web real-time dashboard (MQTT over WebSockets)
├── dashboard.js                 Dashboard logic
├── docker-compose.yml           Service orchestration
├── esp32/                       ESP32 firmware (Arduino .ino)
├── nano33/                      Arduino Nano 33 IoT firmware (IMU)
├── simulator/                   Node.js MQTT data simulator
├── mosquitto/                   MQTT broker configuration
├── influxdb/                    InfluxDB configuration
├── grafana/                     Grafana provisioning & plugins
├── node-red-data/               Node-RED flows
├── sqlite/                      SQLite database
└── images/                      Architecture diagrams & screenshots
```

---

## Tech Stack

| Category | Technology |
|----------|-----------|
| **Embedded** | ESP32 (Arduino), Arduino Nano 33 IoT |
| **Sensors** | DHT22, LSM6DS3 IMU |
| **Protocol** | MQTT (TCP 1883), MQTT over WebSockets (9001) |
| **Broker** | Eclipse Mosquitto |
| **Automation** | Node-RED |
| **Database** | InfluxDB 1.8, SQLite |
| **Visualisation** | Grafana, ApexCharts |
| **Frontend** | HTML5, Vanilla JS, CSS3 (dark cyberpunk theme) |
| **DevOps** | Docker, Docker Compose |

---

## Author

<div align="center">

| | Name | Program | Links |
|--|------|---------|-------|
| 👤 | **Ahmed Almuharaq** | M1 IoT | [GitHub](https://github.com/AhmedAlmuharaq) · [LinkedIn](https://www.linkedin.com/in/almuharaqa/) |

**Institution:** Université Marie et Louis Pasteur, Montbéliard, France
**Year:** 2024–2025

</div>

---

<div align="center">

*Developed for academic purposes as part of the M1 LAS curriculum.*

</div>
