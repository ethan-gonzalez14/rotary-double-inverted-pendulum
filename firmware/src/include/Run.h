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

extern SPI_HandleTypeDef hspi2; //Encoder SPI

void FOCLoop(void);
void LQRLoop(void);

MT6701 motorEncoder(0);
MT6701 pendulumEncoder1(1);

float mt6701_angle = 0.0f;
float mt6701_velocity = 0.0f;
float error_int = 0.0f;

bool run = false;

uint32_t m_time;

uint32_t lastUpdate;
float angle = 0.0f;

const float amplitude = 0.3f;


#ifdef __cplusplus
}
#endif