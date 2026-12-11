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

bool ready;

Control *rdip;

uint32_t m_time;

MT6701 motorEncoder(0);
uint32_t lastUpdate;
float angle = 0.0f;

const float amplitude = 0.05f;
#ifdef __cplusplus
}
#endif