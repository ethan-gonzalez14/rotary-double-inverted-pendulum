#include "Encoder.h"
#include <cmath>

static const uint8_t MT6701_ADDRESS = 0x06;

Encoder::Encoder(int i2cEncoderChannel)
{
    if(i2cEncoderChannel == 1)
    {
        enc_sda_pin = SDA_ENC2;
        enc_scl_pin = SCL_ENC2;
        hi2c = &hi2c2;
    }
    else
    {
        enc_sda_pin = SDA_ENC1;
        enc_scl_pin = SCL_ENC1;
        hi2c = &hi2c1; 
    }

    current_tick = 0;
    last_tick = 0;

    zero_offset = 0.0;
    unwrap_prev_angle = 0.0;

    prev_angle_inst_vel = 0.0;
    prev_time_inst_vel = 0.0;

    unwrapped_encoder_angle = 0.0;

    SetZeroOffset();
}

void Encoder::Service()
{
    current_tick = HAL_GetTick();

    if(current_tick - last_tick >= ENCODER_LOOP_TIME)
    {
        last_tick = current_tick;
        
        CalculateRawAngle();
        CalculateWrappedAngle();
        CalculateUnwrappedAngle();
        CalculateVelocity();
        CalculateWindowVelocity();
    }
}

float Encoder::CalculateRawAngle()
{
    //Read the most significant and least significant registers, storing them in index 0 and 1 of 'i2c_data'
    HAL_I2C_Mem_Read(hi2c, ENCODER_ADDRESS, MSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[0], 1, HAL_MAX_DELAY);
    HAL_I2C_Mem_Read(hi2c, ENCODER_ADDRESS, LSB_REG, I2C_MEMADD_SIZE_8BIT, &i2c_data[1], 1, HAL_MAX_DELAY);

    raw_encoder_angle = (360.0 / 16384.0) * ((uint16_t)(i2c_data[0] << 6) | (uint16_t)(i2c_data[1] >> 2));
    return raw_encoder_angle;
}
float Encoder::CalculateWrappedAngle()
{
    float angle = GetRawAngle();
    angle -= zero_offset;
    wrapped_encoder_angle = std::fmod(360.0 + (std::fmod(angle, 360.0)), 360.0);
    return wrapped_encoder_angle;
}
float Encoder::CalculateUnwrappedAngle()
{
    float angle = GetWrappedAngle();
    unwrap_dtheta = angle - unwrap_prev_angle;
    unwrap_prev_angle = angle;
    if(unwrap_dtheta > 180.0)
    {
        unwrap_dtheta -= 360.0;
    }
    else if(unwrap_dtheta < -180.0)
    {
        unwrap_dtheta += 360.0;
    }
    unwrapped_encoder_angle += unwrap_dtheta;
    return unwrapped_encoder_angle;
}
float Encoder::GetRawAngle()
{
    CalculateRawAngle();
    return raw_encoder_angle;
}
float Encoder::GetWrappedAngle()
{
    CalculateWrappedAngle();
    return wrapped_encoder_angle;
}
float Encoder::GetUnwrappedAngle()
{
    CalculateUnwrappedAngle();
    return unwrapped_encoder_angle;
}
float Encoder::SetZeroOffset()
{
    CalculateRawAngle();
    zero_offset = GetRawAngle();
    return zero_offset;
}
float Encoder::CalculateVelocity() //instantaneous dtheta/dt
{
    float angle = GetUnwrappedAngle();
    float dtheta = angle - prev_angle_inst_vel;
    float dt = current_tick - prev_time_inst_vel;
    encoder_velocity = dtheta / (dt / 1000.0);

    prev_angle_inst_vel = angle;
    prev_time_inst_vel = current_tick;

    return encoder_velocity; //good at higher speeds
}
float Encoder::CalculateWindowVelocity()
{
    for(int i = 0; i < ENC_VEL_SAMPLING_WINDOW_SIZE - 1; i++)
    {
        dthetas[i] = dthetas[i+1];
    }
    float current_angle = GetUnwrappedAngle();
    dthetas[ENC_VEL_SAMPLING_WINDOW_SIZE - 1] = current_angle;
    float dtheta = current_angle - dthetas[0];

    for(int i = 0; i < ENC_VEL_SAMPLING_WINDOW_SIZE - 1; i++)
    {
        dts[i] = dts[i+1];
    }
    float current_time = current_tick;
    dts[ENC_VEL_SAMPLING_WINDOW_SIZE - 1] = current_time;
    float dt = current_time - dts[0];

    if(dt <= 0.0) return 0.0;
    encoder_window_velocity = dtheta / (dt / 1000.0);
    return encoder_window_velocity; //good at slower speeds, but includes latency
}
float Encoder::GetVelocity()
{
    CalculateVelocity();
    return encoder_velocity;
}
float Encoder::GetWindowVelocity()
{
    CalculateWindowVelocity();
    return encoder_window_velocity;
}