#include "Logger.h"
#include "usbd_cdc_if.h"
#include <cstring>
#include <string>
#include "Constants.h"

extern "C" uint8_t UserRxBufferFS[APP_RX_DATA_SIZE];

extern "C" int _write(int file, char *ptr, int len) //printf debugging 
{
    CDC_Transmit_FS((uint8_t *)ptr, len);
    return len;
}
namespace // only within the class
{
    uint32_t current_tick = 0;
    uint32_t last_tick = 0;    
    
    std::string msg_buffer = "";
    std::string rx_buffer = "";
}
namespace Logger
{
    std::string rx_lines = "";
    void Service()
    {
        if (UserRxBufferFS[0] != '\0')
        {
            rx_lines.append((char*)UserRxBufferFS, strnlen((char*)UserRxBufferFS, APP_RX_DATA_SIZE));
            std::memset(UserRxBufferFS, 0, APP_RX_DATA_SIZE);
        }

        current_tick = HAL_GetTick();

        if(current_tick - last_tick >= LOGGER_LOOP_TIME)
        {
            last_tick = current_tick;
            if (msg_buffer.empty()) return;
            uint8_t result = CDC_Transmit_FS(
            (uint8_t*)msg_buffer.c_str(),
            msg_buffer.length() 
            );

            if (result == USBD_OK)
            {
                msg_buffer.clear();
            }
            //Clear to avoid reprinting when service() is called again but print isn't
        }
    }
}
void printVal(float value)
{
    
    //Store integer and decimal parts separately to then concatenate 
    bool neg = value < 0.0f;
    if (neg) value = -value;
    int valInt = (int)value;

    float decPart = (value - valInt) * 10000.0; //6 decimal places
    int valDec = (int)(decPart + 0.5);

    char float_msg[32];
    if (neg) snprintf(float_msg, sizeof(float_msg), "-%d.%04d\r\n", valInt, valDec);
    else snprintf(float_msg, sizeof(float_msg), "%d.%04d\r\n", valInt, valDec);  

    if(msg_buffer.length() + strlen(float_msg) >= MAX_LOGGER_BUFFER_SIZE) return;
    
    msg_buffer += float_msg;
}

void printVal(const char* value)
{
    if(msg_buffer.length() + strlen(value) >= MAX_LOGGER_BUFFER_SIZE) return;
    msg_buffer += value;
}