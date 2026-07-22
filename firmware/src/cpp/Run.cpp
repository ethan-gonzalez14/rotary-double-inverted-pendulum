#include "Run.h"

extern "C" void InitRDIP(void)
{
    enc1 = new Encoder(0);
    enc1->SetZeroOffset();
}

extern "C" void RunRDIP(void)
{
    printVal(enc1->GetAngle());
    //enc1->GetEncoderAngle();
    //HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    //HAL_Delay(1000);
}