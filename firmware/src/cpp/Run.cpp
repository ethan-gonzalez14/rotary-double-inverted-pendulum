#include "Run.h"

extern "C" void InitRDIP(void)
{
    enc1 = new Encoder(0);

    motor = new Motor();

}
#include "usbd_cdc_if.h"

extern "C" void RunRDIP(void)   
{
    //enc1->Service(); //Update internal values
    
    motor->Service();
    Logger::Service();

    //if(HAL_GetTick() - last >= 100)
    //{
        //last = HAL_GetTick();

        
    //}

    motor->SetVel(-180.0);

    /*
    printVal("Unwrapped Angle:    ");
    printVal(enc1->GetUnwrappedAngle());

    printVal("Velocity: ");
    printVal(enc1->GetVelocity());
    HAL_GPIO_TogglePin(SLED.port, SLED.pin);
    */
}