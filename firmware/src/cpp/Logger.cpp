#include "Logger.h"

namespace // Keep these variables private to the file without making a class
{
    uint32_t current_tick = 0;
    uint32_t last_tick = 0;

    char float_msg[32];
    char string_msg[32];

}
namespace Logger
{
    void Service()
    {
        current_tick = HAL_GetTick();

        if(current_tick - last_tick >= LOGGER_LOOP_TIME)
        {
            last_tick = current_tick;
            //
            if(float_msg[0] != '\0')
            {
                CDC_Transmit_FS(
                    (uint8_t*)float_msg,
                    strlen(float_msg)
                );
            }
            if(float_msg[0] != '\0')
            {
                CDC_Transmit_FS(
                    (uint8_t*)string_msg,
                    strlen(string_msg)
                );
            }
            //Clear the first element to avoid reprinting when service() is called again but print isn't
            float_msg[0] = '\0';
            string_msg[0] = '\0';
        }
    }
}
void printVal(float value)
{
    //Store integer and decimal parts separately to then concatenate 
    int valInt = (int)value;

    float decPart = (value - valInt) * 10000.0; //6 decimal places
    if (decPart < 0) decPart = -decPart;
    int valDec = (int)(decPart + 0.5);

    snprintf(float_msg, sizeof(float_msg), "%d.%04d\r\n", valInt, valDec);  
}

void printVal(const char* value)
{
    std::strcpy(string_msg, value);
}
