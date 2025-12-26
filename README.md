# Fully Actuated Hexrotor – Simulink Controller

This repository contains a **work-in-progress, hardware-deployable Simulink control architecture**
for a **fully actuated hexrotor UAV with fixed cant angles**.  
The controller is designed to enable **independent force and torque control** beyond conventional underactuated multirotors.

---

## Motivation
Conventional multirotors are underactuated and cannot independently track position and attitude.
Fully actuated hexrotors enable:
- Decoupled force–torque control
- Aggressive maneuvering
- Interaction-rich tasks (aerial manipulation, contact)

This project focuses on building a **realistic Simulink controller suitable for onboard deployment**.

---

## System Overview
- Platform: Fully actuated hexrotor with fixed cant angle rotors
- Control framework: Model-based control in Simulink
- Target: Real-time, embedded-compatible architecture

---

## Controller Architecture
The controller follows a hierarchical structure:
1. Outer-loop position / force command
2. Inner-loop attitude and angular rate control
3. Control allocation for fully actuated rotor configuration

---

## Repository Structure

├── Hardware_Controller/
├── Software_controller/
├── Instructions/
├── README.md

# Fully-Actuated-Hexrotor-Simulink-Controller
