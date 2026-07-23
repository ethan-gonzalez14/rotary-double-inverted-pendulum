#pragma once
#include "main.h"

const int ENC_VEL_SAMPLING_WINDOW_SIZE = 10; // how many dtheta/dt samples to take to calculate velocity;



struct GPIOpin
{
    GPIO_TypeDef* port;
    uint16_t pin;
};

namespace GPIO
{
    //Status LED
    inline constexpr GPIOpin SLED{GPIOA, GPIO_PIN_2};
    //MT6701 encoder I2C pins
    inline constexpr GPIOpin SDA_ENC1{GPIOB, GPIO_PIN_9};
    inline constexpr GPIOpin SCL_ENC1{GPIOA, GPIO_PIN_15};
    inline constexpr GPIOpin SDA_ENC2{GPIOF, GPIO_PIN_0};
    inline constexpr GPIOpin SCL_ENC2{GPIOA, GPIO_PIN_9};
    //
}

