#pragma once
#include "main.h"
#include <cmath>

/*
 * System Constants
 */
const uint32_t CLOCK_FREQ = 144e6;

//const uint16_t TIM1_ARR = 2879; // + 1 = 2880 --> 144e6 / 2880 = 50khz PWM
/*

*/
const float V_DC = 24.0f;

const uint8_t ENC_VEL_SAMPLING_WINDOW_SIZE = 5; // how many dtheta/dt samples to take to calculate velocity
const uint16_t mt6701_LOOP_TIME = 1; // 1ms = 1khz loop

const uint16_t LOGGER_LOOP_TIME = 20; // 20ms = 50hz loop
const uint16_t MAX_LOGGER_BUFFER_SIZE = 512;

const uint16_t MOTOR_PWM_ARR = 2879;
const uint16_t MOTOR_LOOP_TIME = 20; // 20ms = 50hz loop

const uint16_t MOTOR_ENCODER_LOOP_TIME = 1; //
const uint16_t MOTOR_ENCODER_VEL_SAMPLING_WINDOW_SIZE = 8; //

const uint16_t CONTROL_SYSTEM_LOOP_TIME = 5;

/*
* Math
*/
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
    inline constexpr GPIOpin SLED{GPIOA, GPIO_PIN_3};
    //MT6701 encoder SPI Chip Select pins
    inline constexpr GPIOpin MOTOR_ENC_CS{GPIOB, GPIO_PIN_12};
    inline constexpr GPIOpin PENDULUM_ENC1_CS{/*    choose pins    */};
    inline constexpr GPIOpin PENDULUM_ENC2_CS{/*    choose pins    */};
    //Motor pins
    //Input
    inline constexpr GPIOpin BTN{GPIOE, GPIO_PIN_2};
}

