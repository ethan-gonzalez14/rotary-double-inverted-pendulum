#pragma once
#include "main.h"
#include <cmath>

/*
 * System Constants
 */
const uint32_t CLOCK_FREQ = 144e6;

const float V_DC = 24.0f; // motor voltage

/*
 * Encoder Constants
 */

const float MOTOR_OFFSET = 133.3960f; // mechanical angle offset
const float PENDULUM1_OFFSET = 297.794f - 180.0f - 0.0673f;
const float PENDULUM2_OFFSET = 308.4082f - 1.604f + 1.25f; 

const uint16_t LOGGER_LOOP_TIME = 20; // 20ms = 50hz loop
const uint16_t MAX_LOGGER_BUFFER_SIZE = 512;

/*
* Math
*/
const float CONST_PI = 3.14159265358979323846f;
const float DEG2RAD = CONST_PI / 180.0f;
const float RAD2DEG = 180.0f / CONST_PI;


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
    inline constexpr GPIOpin PENDULUM_ENC1_CS{GPIOA, GPIO_PIN_4};
    inline constexpr GPIOpin PENDULUM_ENC2_CS{GPIOC, GPIO_PIN_12};
    //Motor pins
    //Input
    inline constexpr GPIOpin BTN{GPIOE, GPIO_PIN_2};
}
