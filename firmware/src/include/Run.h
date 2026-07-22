#pragma once

#include "Constants.h"
#include "Logger.h"
#include "Encoder.h"

using namespace GPIO;

//C++ and C compatibility 
#ifdef __cplusplus
extern "C" {
#endif

void InitRDIP(void);
void RunRDIP(void);
void RunGetData(void);

Encoder *enc1;

#ifdef __cplusplus
}
#endif