#pragma once

#include "Constants.h"
#include "Logger.h"
#include "Encoder.h"
#include "Motor.h"
#include "MotorEncoder.h"

using namespace GPIO;

//C++ and C compatibility 
#ifdef __cplusplus
extern "C" {
#endif

void InitRDIP(void);
void RunRDIP(void);
void RunGetData(void);

Encoder *enc1;

Motor *motor;

#ifdef __cplusplus
}
#endif