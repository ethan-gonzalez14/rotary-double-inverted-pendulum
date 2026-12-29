# Rotary Double Inverted Pendulum (RDIP)

**Author: Ethan Gonzalez**

**Work in progress**

## Overview

A rotary double inverted pendulum is a system consisting of two connected pendulums that must be balanced in an upright position using a rotating motor-driven arm. This project involves custom PCB design, magnetic position sensing, motor control, and control theory to stabilize 2 pendulums.

## Current Project Status
So far, stabilization of a single pendulum has been achieved. 

![Single Pendulum Stabilization](media/RDIP_single-pendulum-stabilization.gif)
*No swing-up control yet. The pendulum must be manually positioned upright to start.*

![Assembled Hardware](media/RDIP_pcb-pendulums-encoders-wired.jpg)
*All 3D printed parts, PCBs, and the motor assembled, wired, and powered*

## Hardware Overview

![Custom PCB](media/RDIP_3D_PCB_render.png)
*3D render of the custom microcontroller/driver PCB.*

The system is built around an STM32G431 microcontroller and custom-designed PCBs.

- **Microcontroller:** STM32G431VBT6.
- **Motor driver:** DRV8300DPWR and 6x MOSFETs.
- **Power:** 24V input for the motor stage, 12V regulator for gate driving, and a 3.3V regulator for MCU and logic.
- **Position sensing:** MT6701 magnetic rotary encoders on a separate custom PCB.
  
Schematics are included in the repo.

## Firmware

Firmware is developed in C and C++ using STM32CubeMX, CMake, and VS Code.

- **Encoder communication:** MT6701 angle data communicated over SSI (via STM32 SPI) at 1 MHz.
- **PWM generation:** 25 kHz running on the mcu's TIM1.
- **Field-oriented control:** Estimated current mode FOC for the three-phase brushless CubeMars Gimbal GL60 KV25 motor with back-EMF and inductive lag compensation.
- **Filtering:** Velocity from MT6701 angle data is estimated with an alpha-beta filter at 1 kHz.
- **Control algorithm:** LQR state-feedback gains are multiplied by the current system's state vector to calculate motor control input (torque).

## Mechanical Design

![CAD Assembly](media/RDIP_cad-assembly.png)
*CAD assembly of all of the hardware (aided calculations of physical parameters of the system in order to get accurate gains from LQR).*

All 3D printed parts were designed in SolidWorks.

- **Base:** Supports the main PCB controller, GL60 motor, and motor encoder PCB
- **Rotary arm assembly:** Houses the magnet for the motor's encoder and connects to the first pendulum joint.
- **Pendulum joints:** Two custom housings, each containing an encoder PCB, a shafts attached to a diametric magnet, and two ball bearing.
- **Link attachments:** Connection from the aluminum pendulum links to their encoder shaft.

## Repository Structure

- `firmware/` — All STM32 firmware source code, configuration, and build files.
- `firmware/src/` — C++ classes for field-oriented control, encoder communication, feedback stabilization, and logging.
- `hardware/` — Hardware documentation, CAD files, and circuit schematics.
- `media/` — Images and videos of designs and working demonstrations.
- `README.md` — Project overview and development status.