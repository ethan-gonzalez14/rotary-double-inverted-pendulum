#pragma once
#include "Constants.h"
#include "main.h"
#include "Logger.h"

using namespace GPIO;

static const uint8_t MSB_REG = 0x03;
static const uint8_t LSB_REG = 0x04;

extern "C" {
    extern SPI_HandleTypeDef hspi1;
    extern SPI_HandleTypeDef hspi2;
    extern SPI_HandleTypeDef hspi3;
}

class MT6701
{
    private:
        
        uint32_t current_tick;
        uint32_t last_tick;

        GPIOpin CHIP_SELECT;
        SPI_HandleTypeDef *hspi;

        float CalculateRawAngle();
            float raw_mt6701_angle;

        float CalculateWrappedAngle();
            float wrapped_mt6701_angle;
        
        float CalculateUnwrappedAngle();
            float unwrapped_mt6701_angle;
            float unwrap_dtheta;
            float unwrap_prev_angle;

        float CalculateVelocity();
            float mt6701_velocity;
            float dthetas[ENC_VEL_SAMPLING_WINDOW_SIZE + 1] = {};
            float dts[ENC_VEL_SAMPLING_WINDOW_SIZE + 1] = {};

        float zero_offset;
    public:
        MT6701(int encID);

        void Service();

        float GetRawAngle();
        float GetWrappedAngle();
        float GetUnwrappedAngle();

        float SetZeroOffset();

        float GetVelocity();
        float GetWindowVelocity();
    

};