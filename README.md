# Autonomous Fire Fighter Robot Car

A 4WD autonomous **firefighting robotic vehicle** integrating multi-directional IR flame sensors, gas/smoke detection, motor navigation, a relay-controlled water pump, and a servo-actuated sweeping nozzle to locate and extinguish small fires automatically.

---

## Robot Prototype

![Fire Fighter Robot Car](images/fire_fighter_robot.jpg)

---

## Key Features
- **3-Zone Flame Localization:** Left, Center, and Right IR flame sensors steer the 4WD chassis directly toward the ignition source.
- **Gas/Smoke Alerting:** Analog MQ-2 sensor triggers an audible alarm when smoke/combustible gas exceeds threshold.
- **Automated Water Extinguishing:** Relay-driven submersible pump paired with a servo-sweeping water hose extinguishes flames across a 70° arc.

---

## Hardware Components
- Arduino Uno Microcontroller
- 3x IR Flame Sensor Modules (`D2`, `D3`, `D4`) + MQ-2 Gas Sensor (`A0`)
- L298N Dual H-Bridge Motor Driver (`D5–D10`) + 4x Geared DC Motors
- 5V Single-Channel Relay Module (`D11`) + Mini DC Water Pump + Water Tank
- SG90 Micro Servo (`D12`) for nozzle sweep

---

## Author
**Mohamed Ahmed Hemida** — Mechatronics Engineering  
- GitHub: [@mhemida0](https://github.com/mhemida0)  
- LinkedIn: [linkedin.com/in/mhemida0](https://www.linkedin.com/in/mhemida0/)  
- Email: `m.hemida.eng@gmail.com`
