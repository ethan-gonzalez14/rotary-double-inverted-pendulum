#pragma once
#include "usbd_cdc_if.h"
#include <cstring>
#include "Constants.h"

namespace Logger
{
    void Service();
}

void printVal(float value);

void printVal(const char* value);

// Add logVal to sdcard