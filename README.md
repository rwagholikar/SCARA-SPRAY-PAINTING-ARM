# SCARA Robotic Arm for Automated Spray Painting

A 3D-printed **SCARA (Selective Compliance Assembly Robot Arm)** designed for automated spray-painting applications, controlled via **Bluetooth** using an Arduino, CNC Shield, two stepper motors, and a relay-actuated spray mechanism.

## Demo

![SCARA Spray Painting Arm](scara_arm.jpeg)

<!-- If you uploaded demo.mp4 under 25 MB, GitHub will play it when you drag it into the README editor, or link it below: -->
- Watch the demo video: [demo.mp4](demo.mp4)

## Hardware Components
- **Microcontroller:** Arduino Uno + CNC Shield
- **Actuators:** 2× Stepper Motors (Base / X-Axis & Arm / Y-Axis) + Stepper Drivers (A4988/DRV8825)
- **Wireless Control:** HC-05 / HC-06 Bluetooth Module (`D10` RX, `D11` TX)
- **Spray Mechanism:** Single-channel Relay Module (`D12`) controlling the spray actuator
- **Structure:** 3D-printed white SCARA frame with linear guide rods and lead screw[cite: 4]

## Wiring Pinout

| Component | Arduino / CNC Shield Pin |
| :--- | :--- |
| Driver Enable (`EN`) | `D8` (Active LOW) |
| Motor 1 (Base) `X_STEP` / `X_DIR` | `D2` / `D5` |
| Motor 2 (Arm) `Y_STEP` / `Y_DIR` | `D3` / `D6` |
| Bluetooth `TX` → Arduino `RX` | `D10` |
| Bluetooth `RX` ← Arduino `TX` | `D11` |
| Spray Relay (`RELAY_PIN`) | `D12` |


<img width="360" height="640" alt="arm gif" src="https://github.com/user-attachments/assets/6e9cb335-637a-4b18-8aad-0a77cb15199c" />


## Bluetooth Control Commands

Send these single characters using any Bluetooth Serial app (e.g., *Serial Bluetooth Terminal*):

| Character | Action |
| :--- | :--- |
| `L` / `R` | Move Motor 1 (Base) Forward / Backward |
| `U` / `D` | Move Motor 2 (Arm) Forward / Backward |
| `S` | Stop Motor Movement |
| `P` | Toggle Spray Relay ON / OFF |
| `O` / `X` | Force Spray ON / OFF |
| `A` | Run Automated Painting Cycle (Spray ON → Move X & Y → Spray OFF) |

## Code
- [`scara_bluetooth_spray.ino`](scara_bluetooth_spray.ino) — Main Arduino sketch with Bluetooth control, relay spray trigger, and automated cycle.

## Author
**Ruturaj Wagholikar** — Final-Year B.Tech Automation & Robotics Engineering Student  
[GitHub](https://github.com/rwagholikar) • [LinkedIn](https://www.linkedin.com/in/ruturaj-wagholikar-51a74128b)
