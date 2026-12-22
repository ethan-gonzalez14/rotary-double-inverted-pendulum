#include "FOC.h"
#include <cmath>
#include <algorithm>

void FOC::Init()
{
    
    duty_cycle_U = 0.0f;
    duty_cycle_V = 0.0f;
    duty_cycle_W = 0.0f;
}
void FOC::Service()
{
    SetPhasePWM(duty_cycle_U, duty_cycle_V, duty_cycle_W);
}
void FOC::CalculatePhaseVoltage(float desired_torque, float current_angle, float current_velocity)
{
    current_angle *= DEG2RAD;
    current_velocity *= DEG2RAD;
    m_theta_e = (current_angle * MOTOR_POLE_PAIRS) + THETA_ELECTRICAL_OFFSET; // mechanical angle --> electrical angle

    m_i_q = desired_torque / K_t; // torque --> current
    m_i_q = std::clamp(m_i_q, -MAX_CURRENT, MAX_CURRENT); // limit current to max current
    m_u_q = m_i_q * MOTOR_PHASE_RESISTANCE; // current --> voltage

    m_u_q += K_e * current_velocity; // back-EMF compensation

    m_u_d = -m_i_q * MOTOR_PHASE_INDUCTANCE * MOTOR_POLE_PAIRS * current_velocity; // lag compensation

    float magnitude = sqrtf(m_u_d * m_u_d + m_u_q * m_u_q);
    if (magnitude > MAX_VOLTAGE)
    {
        float scale = MAX_VOLTAGE / magnitude;
        m_u_d *= scale;
        m_u_q *= scale;
    }

    float sin_theta = sinf(m_theta_e);
    float cos_theta = cosf(m_theta_e);

    /*
        Only for phase-current measurements; skipped when estimating current as my pcb has no current sensing

        //Clarke Transform: uvw -> alpha-beta
        m_i_alpha = TWO_THIRDS * (m_current_U - 0.5f * (m_current_V + m_current_W));
        m_i_beta = TWO_THIRDS * (sqrt3_over2) * (m_current_V - m_current_W);

        //Park Transform: alpha-beta -> dq
        m_i_d = m_i_alpha * cos_theta + m_i_beta * sin_theta;
        m_i_q = -m_i_alpha * sin_theta + m_i_beta * cos_theta;

    */
    //Inverse Park Transform: dq -> alpha-beta
    m_u_alpha = m_u_d * cos_theta - m_u_q * sin_theta;
    m_u_beta = m_u_d * sin_theta + m_u_q * cos_theta;

    //Inverse Clarke Transform: alpha-beta -> uvw
    m_volt_U = m_u_alpha;
    m_volt_V = -0.5f * m_u_alpha + (sqrt3_over2) * m_u_beta;
    m_volt_W = -0.5f * m_u_alpha - (sqrt3_over2) * m_u_beta;

    // Convert voltage to duty cycle

    float u_max = std::max({m_volt_U, m_volt_V, m_volt_W});
    float u_min = std::min({m_volt_U, m_volt_V, m_volt_W});

    float u_offset = 0.5f * (u_max + u_min);

    float u_a_svpwm = m_volt_U - u_offset;
    float u_b_svpwm = m_volt_V - u_offset;
    float u_c_svpwm = m_volt_W - u_offset;

    duty_cycle_U = 0.5f + u_a_svpwm / V_DC;
    duty_cycle_V = 0.5f + u_b_svpwm / V_DC;
    duty_cycle_W = 0.5f + u_c_svpwm / V_DC;

}

void FOC::SetPhasePWM(float U, float V, float W)
{
    pwm_output::SetPhaseDutyCycle(U, V, W);
}
