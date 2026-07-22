#include "Logger.h"

void printVal(double value)
{
    char msg[32];

    snprintf(msg, sizeof(msg), "%.6f\r\n", value);

    CDC_Transmit_FS(
        (uint8_t*)msg,
        strlen(msg)
    );
}

void printVal(const char* value)
{
    
    CDC_Transmit_FS(
        (uint8_t*)value,
        strlen(value)
    );
}
