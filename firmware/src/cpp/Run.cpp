#include "Run.h"
#include <cmath>
#include "pwm_output.h"

extern TIM_HandleTypeDef htim1;
extern SPI_HandleTypeDef hspi2;

extern "C" void InitRDIP(void)
{
    HAL_Delay(5000);

    pwm_output::Init(&htim1);

    //ready = 0;    
    //HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);

    //MotorEncoder::Init();
    lastUpdate = HAL_GetTick();
Logger::Service();
}
extern "C" void RunRDIP(void)   
{
    Logger::Service();
    
    if(HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_RESET);
        //HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_3);
        //printVal("Button Pressed & PWM\r\n");
        //pwm_output::SetDutyCycle(3, 0.25f);
    
        uint32_t now = HAL_GetTick();

    if (now - lastUpdate >= 1)
    {
        lastUpdate = now;

        float U = 0.5f + amplitude * sinf(angle);
        float V = 0.5f + amplitude * sinf(angle - 2.0f * 3.14159f / 3.0f);
        float W = 0.5f + amplitude * sinf(angle + 2.0f * 3.14159f / 3.0f);

        pwm_output::SetPhaseDutyCycle(U, V, W);

        angle += 0.02f;

        if (angle >= 2.0f * 3.14159f)
            angle -= 2.0f * 3.14159f;

        motorEncoder.Service();
        printVal("Motor Encoder Angle:    ");
        printVal(motorEncoder.GetRawAngle());
    }
}

    else
    {
        HAL_GPIO_WritePin(SLED.port, SLED.pin, GPIO_PIN_SET);
        pwm_output::SetPhaseDutyCycle(0.0f, 0.0f, 0.0f);
        printVal("Button Released\r\n");
    }    

}