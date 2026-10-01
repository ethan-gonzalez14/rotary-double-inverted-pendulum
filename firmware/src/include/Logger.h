#pragma once
#include <stdio.h>

extern "C" int _write(int file, char *ptr, int len); //printf debugging

namespace Logger
{
    void Service();
}

void printVal(float value);

void printVal(const char* value);

// Add logVal to sdcard