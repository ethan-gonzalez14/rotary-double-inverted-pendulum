# Rotary Double Inverted Pendulum (RDIP)

**Work in progress**

## Overview

A rotary double inverted pendulum is a system consisting of two connected pendulums that must be balanced in an upright position using a rotating motor-driven arm. Unlike a conventional pendulum, the system has multiple coupled degrees of freedom, making stabilization significantly more challenging.

This project involves designing and building a custom embedded control system to stabilize the pendulums in real time. It combines custom PCB design, magnetic position sensing, motor control, and control theory, with the eventual goal of implementing a Linear Quadratic Regulator (LQR).

## Hardware

The system is built around an STM32G431 microcontroller and custom-designed PCBs.

Key components include:
- **Microcontroller:** STM32G431RBT6
- **Motor drivers:** DRV8300-based three-phase gate drivers
- **Position sensing:** MT6701 magnetic rotary encoders
- **Motor control:** Three-phase brushless DC motor control
- **Custom PCBs:** Two revisions designed to integrate the microcontroller, motor drivers, power circuitry, and peripheral connections

PCB designs and schematics are included in the repository.

## Firmware

Firmware is developed in C and C++ using STM32CubeMX, CMake, and VS Code.

Implemented functionality includes:
- **Peripheral configuration:** STM32 timer configuration and other microcontroller peripherals.
- **Encoder communication:** I2C with MT6701 magnetic encoders for angular position measurements.
- **PWM generation:** Timer-based PWM generation for DC motor control.

In progress:
- **Field-oriented control (FOC):** Implementation of motor control algorithms for precise torque and position control.
- **Control algorithms:** Development toward an LQR controller for stabilizing the pendulum system while PID for simple motor control.

The PWM driver and FOC implementation are currently on the separate development branch [pcb-v2/foc](https://github.com/ethan-gonzalez14/rotary-double-inverted-pendulum/tree/pcb-v2/foc) and have not yet been validated on hardware. Encoder communication will be changed to SPI.

## Development Progress

The project has gone through two custom PCB revisions. The first revision exposed hardware issues that required a redesign of the PCB. A second revision was subsequently designed, but the second PCB has not been tested further.

Firmware development has progressed beyond basic microcontroller configuration to include encoder communication and an implementation of PWM generation and field-oriented motor control.

**Current status:**
- Two custom PCB revisions designed and assembled.
- STM32 firmware and peripheral configuration developed.
- Magnetic encoder communication implemented.
- PWM driver and FOC firmware implemented, not yet tested on hardware.
- Full motor-control integration and pendulum stabilization remain in progress.

## Repository Structure

- `firmware/` — All STM32 firmware source code, configuration, and build files.
- `firmware/src/` — C++ Classes for motor control, encoder communication, control algorithms, and logging.
- `hardware/` — Hardware documentation, CAD files, circuit schematics, and PCB design files.
- `README.md` — Project overview and development status.

## Images

![Custom PCB](images/PCB-v2-3D-render.png)
*Custom-designed PCB with the STM32 microcontroller, motor driver, and other circuitry.*

![Assembled Hardware](images/PCB-Motor-Mount.png)
*Solidworks CAD assembly with the PCB mounted to the motor assembly.*
