#pragma once

#include "Constants.h"
#include "Logger.h"
#include "MT6701.h"
#include "Control.h"

using namespace GPIO;

//C++ and C compatibility 
#ifdef __cplusplus
extern "C" {
#endif

void InitRDIP(void);
void RunRDIP(void);

void FOCLoop(void);
void LQRLoop(void);

MT6701 motorEncoder(0);

float mt6701_angle = 0.0f;
float mt6701_velocity = 0.0f;

bool ready;

uint32_t m_time;

uint32_t lastUpdate;
float angle = 0.0f;

const float amplitude = 0.3f;


#ifdef __cplusplus
}
#endif