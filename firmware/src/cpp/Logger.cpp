#include "Logger.h"

void printVal(double value)
{
    static char msg[32];

    //Store integer and decimal parts separately to then concatenate 
    int valInt = (int)value;

    double decPart = (value - valInt) * 1000000.0; //6 decimal places
    if (decPart < 0) decPart = -decPart;
    int valDec = (int)(decPart + 0.5);

    snprintf(msg, sizeof(msg), "%d.%06d\r\n", valInt, valDec);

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
