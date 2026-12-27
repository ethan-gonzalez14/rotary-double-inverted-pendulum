#pragma once

#include "Constants.h"
#include "Logger.h"
#include "MT6701.h"
#include "FOC.h"

using namespace GPIO;

//C++ and C compatibility 
#ifdef __cplusplus
extern "C" {
#endif

void InitRDIP(void);
void RunRDIP(void);

extern TIM_HandleTypeDef htim1; //PWM & 25kHz Loop
extern TIM_HandleTypeDef htim6; //1kHz Loop

extern SPI_HandleTypeDef hspi1; //Encoder SPI
extern SPI_HandleTypeDef hspi2; 

void FOCLoop(void);
void LQRLoop(void);

MT6701 motorEncoder(0);
MT6701 pendulumEncoder1(1);
MT6701 pendulumEncoder2(2);

float motor_angle = 0.0f;
float motor_velocity = 0.0f;

float pendulum_angle1 = 0.0f;
float pendulum_velocity1 = 0.0f;

float pendulum_angle2 = 0.0f;
float pendulum_velocity2 = 0.0f;

float goal_torque = 0.0f;

// Dashboard & Control flags/variables

bool can_run = false;
bool button_can_run = false;
bool enable_led = false;

#ifdef __cplusplus
}
#endif