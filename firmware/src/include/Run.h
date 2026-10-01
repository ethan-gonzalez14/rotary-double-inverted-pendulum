#pragma once

#include "Constants.h"
#include "Logger.h"
#include "Encoder.h"
#include "Motor.h"
#include "MotorEncoder.h"

#include "Control.h"

using namespace GPIO;

//C++ and C compatibility 
#ifdef __cplusplus
extern "C" {
#endif

void InitRDIP(void);
void RunRDIP(void);

bool ready;

Control *rdip;

uint32_t m_time;


#ifdef __cplusplus
}
#endif