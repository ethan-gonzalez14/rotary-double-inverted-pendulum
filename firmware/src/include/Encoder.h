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

        uint32_t current_tick;
        uint32_t last_tick;

        float CalculateRawAngle();
            float raw_encoder_angle;

        float CalculateWrappedAngle();
            float wrapped_encoder_angle;
        
        float CalculateUnwrappedAngle();
            float unwrapped_encoder_angle;
            float unwrap_dtheta;
            float unwrap_prev_angle;

        float CalculateVelocity();
            float encoder_velocity;
            float prev_angle_inst_vel;
            float prev_time_inst_vel;

        float CalculateWindowVelocity();
            float encoder_window_velocity;
            float dthetas[ENC_VEL_SAMPLING_WINDOW_SIZE] = {};
            float dts[ENC_VEL_SAMPLING_WINDOW_SIZE] = {};

        float zero_offset;
    public:
        Encoder(int i2cEncoderChannel);
        
        void Service();

        float GetRawAngle();
        float GetWrappedAngle();
        float GetUnwrappedAngle();

        float SetZeroOffset();

        float GetVelocity();
        float GetWindowVelocity();
    

};