#pragma once
#include <stdio.h>
#include <string>

extern "C" int _write(int file, char *ptr, int len); //printf debugging

namespace Logger
{
    void Service();
    extern std::string rx_lines;
}

void printVal(float value);

void printVal(const char* value);

// Add logVal to sdcard