#pragma once
#include "Constants.h"
#include "main.h"
#include "Logger.h"

using namespace GPIO;

static const uint8_t ENCODER_ADDRESS = 0x06 << 1;
static const uint8_t MSB_REG = 0x03;
static const uint8_t LSB_REG = 0x04;

extern "C" {
    extern I2C_HandleTypeDef hi2c1;
    extern I2C_HandleTypeDef hi2c2;
}

class Encoder
{
    private:
        I2C_HandleTypeDef *hi2c;
        GPIOpin enc_sda_pin;
        GPIOpin enc_scl_pin;

        uint8_t i2c_data[2];

        uint16_t encoder_angle;

    public:
        Encoder(int i2cEncoderChannel);
        double GetEncoderAngle();
    

};