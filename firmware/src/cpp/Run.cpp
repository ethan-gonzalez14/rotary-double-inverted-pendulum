#include "Run.h"

void RunRDIP(void)
{
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2);
    HAL_Delay(1000);
}