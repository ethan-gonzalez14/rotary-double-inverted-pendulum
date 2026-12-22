#pragma once
#include <cmath>
#include "Constants.h"
#include "pwm_output.h"
#include "Logger.h"

//extern TIM_HandleTypeDef htim1;

//  MOTOR CONSTANTS

const float MOTOR_KV = 21.5f; //    RPM/V
const float MOTOR_PHASE_RESISTANCE = 2.75f; // Ohms
const float MOTOR_PHASE_INDUCTANCE = 0.00272f / 2.0f; // Henry - for lag compensation

const float K_t = 0.450f; // Nm/A
const float K_e = (30.0f / M_PI) / (MOTOR_KV * std::sqrt(3.0f));

const uint8_t MOTOR_POLE_PAIRS = 14;

const float THETA_ELECTRICAL_OFFSET = -188.9209f * DEG2RAD; //296.2798f * DEG2RAD; <- for the magnet mounted w/o an arm for testing

const float MAX_VOLTAGE = 13.8564f;
const float MAX_CURRENT = 10.0; // A

const float sqrt3_over2 = std::sqrt(3.0f) / 2.0f;

const float TWO_THIRDS = 2.0f / 3.0f;

class FOC
{
    private:

            
        // Stationary frame components
            //electrical & mechanical angles + vel
            inline static float m_theta_e;
            //voltage for each phase
            inline static float m_volt_U;
            inline static float m_volt_V;
            inline static float m_volt_W;
            //current for each phase
            inline static float m_current_U;
            inline static float m_current_V;
            inline static float m_current_W;
        
        // Stationary orthogonal frame
            inline static float m_u_alpha;
            inline static float m_u_beta;
            inline static float m_i_alpha;
            inline static float m_i_beta;
    public:
        // Rotating Frame
            inline static float m_u_d;
            inline static float m_u_q;
            inline static float m_i_d;
            inline static float m_i_q;


            inline static float estimated_iq = 0.0f;
            inline static float estimated_id = 0.0f;

        //duty cycle for each phase
        inline static float duty_cycle_U;
        inline static float duty_cycle_V;
        inline static float duty_cycle_W;

    //public:
        FOC();
        static void Init();
        static void Service();
        static void CalculatePhaseVoltage(float desired_torque, float current_angle, float current_velocity);
        static void SetPhasePWM(float U, float V, float W);
};