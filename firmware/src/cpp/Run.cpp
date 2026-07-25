#include "Run.h"

extern "C" void InitRDIP(void)
{
    enc1 = new Encoder(0);
    enc1->SetZeroOffset();
}
//need to add a service function and potentially a separate logger function
extern "C" void RunRDIP(void)   


{
    enc1->Service(); //Update internal values
    Logger::Service();


    /*
    printVal("Unwrapped: ");
    printVal(enc1->GetUnwrappedAngle());
    printVal("Wrapped: ");
    printVal(enc1->GetWrappedAngle());
    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    */

    //enc1->GetEncoderAngle();
    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());
    //HAL_Delay(2);

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    //HAL_Delay(2);

    printVal("Window Velocity: ");
    printVal(enc1->GetWindowVelocity());
    //HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    //HAL_Delay(2);

}