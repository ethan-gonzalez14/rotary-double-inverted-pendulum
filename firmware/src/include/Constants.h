#pragma once
#include "main.h"

/*
 * System Constants
 */
const uint32_t CLOCK_FREQ = 144e6;

//const uint16_t TIM1_ARR = 2879; // + 1 = 2880 --> 144e6 / 2880 = 50khz PWM
/*

*/
const float V_DC = 24.0f;

const uint8_t ENC_VEL_SAMPLING_WINDOW_SIZE = 5; // how many dtheta/dt samples to take to calculate velocity
const uint16_t ENCODER_LOOP_TIME = 1; // 1ms = 1khz loop

const uint16_t LOGGER_LOOP_TIME = 20; // 20ms = 50hz loop
const uint16_t MAX_LOGGER_BUFFER_SIZE = 512;

const uint16_t MOTOR_PWM_ARR = 5759;
const uint16_t MOTOR_LOOP_TIME = 20; // 20ms = 50hz loop

const uint16_t MOTOR_ENCODER_LOOP_TIME = 1; //
const uint16_t MOTOR_ENCODER_VEL_SAMPLING_WINDOW_SIZE = 8; //

const uint16_t CONTROL_SYSTEM_LOOP_TIME = 5;

/*
* Math
*/

const float M_PI = 3.14159265358979323846f;
const float DEG2RAD = M_PI / 180.0f;


/*
 * GPIO Pin Definitions
 */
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
    //Motor pins
    inline constexpr GPIOpin DIR_MOTOR{GPIOA, GPIO_PIN_3};
    //Input
    inline constexpr GPIOpin BTN1{GPIOB, GPIO_PIN_11};
    inline constexpr GPIOpin BTN2{GPIOB, GPIO_PIN_12};
}

