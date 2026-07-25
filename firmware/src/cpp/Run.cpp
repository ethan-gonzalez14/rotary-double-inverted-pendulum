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

    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    HAL_GPIO_TogglePin(SLED.port, SLED.pin);

}