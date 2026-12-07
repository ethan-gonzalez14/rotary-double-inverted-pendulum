#pragma once
#include <cmath>
#include "Constants.h"
#include "pwm_output.h"

extern TIM_HandleTypeDef htim1;

extern "C"
{
    TIM_HandleTypeDef* timer1 = &htim1; // timer for PWM output
}

//  MOTOR CONSTANTS

const float MOTOR_KV = 25.0f; //    RPM/V
const float MOTOR_PHASE_RESISTANCE = 5.5f; // Ohms
const float MOTOR_PHASE_INDUCTANCE = 2.72f; // Henry - for lag compensation

const float K_t = 0.205f; // Nm/A
const float K_e = (30.0f / M_PI) / (MOTOR_KV * std::sqrt(3.0f));

const uint8_t MOTOR_POLE_PAIRS = 14;

const float THETA_ELECTRICAL_OFFSET = 0.0f; // To be measured

const float MAX_VOLTAGE = 8.0f;
const float MAX_CURRENT = 1.0f; // A

const float sqrt3_over2 = std::sqrt(3.0f) / 2.0f;

const float TWO_THIRDS = 2.0f / 3.0f;

class FOC
{
    private:

            
        // Stationary frame components
            //electrical & mechanical angles + vel
            static float m_theta_e;
            //voltage for each phase
            static float m_volt_U;
            static float m_volt_V;
            static float m_volt_W;
            //current for each phase
            static float m_current_U;
            static float m_current_V;
            static float m_current_W;

        // Stationary orthogonal frame
            static float m_u_alpha;
            static float m_u_beta;
            static float m_i_alpha;
            static float m_i_beta;

        // Rotating Frame
            static float m_u_d;
            static float m_u_q;
            static float m_i_d;
            static float m_i_q;

        //duty cycle for each phase
        static float duty_cycle_U;
        static float duty_cycle_V;
        static float duty_cycle_W;

    public:
        FOC();
        static void Init();
        static void CalculatePhaseVoltage(float desired_torque, float current_angle, float current_velocity);
        static void SetPhasePWM(float duty_cycle_U, float duty_cycle_V, float duty_cycle_W);
};