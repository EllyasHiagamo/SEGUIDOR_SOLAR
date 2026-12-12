#include "PID.h"

PID::PID(float kp, float ki, float kd, float outMin, float outMax)
    : kp(kp), ki(ki), kd(kd),
      integral(0.0f), errAnterior(0),
      outMin(outMin), outMax(outMax)
{
}

int16_t PID::compute(int16_t error, float dt)
{
    // Proporcional
    float P = this->kp * (float)error;

    // Integral com proteção anti-windup
    float I = 0.0f;
    if (this->ki > 0.0f)
    {
        this->integral += (float)error * dt;
        float maxInt = this->outMax / this->ki;
        float minInt = this->outMin / this->ki;
        if (this->integral > maxInt)
            this->integral = maxInt;
        else if (this->integral < minInt)
            this->integral = minInt;
        I = this->ki * this->integral;
    }

    // Derivativo
    float D = this->kd * (float)(error - this->errAnterior) / dt;
    this->errAnterior = error;

    // Soma e limita a saída
    float output = P + I + D;
    if (output > this->outMax)
        output = this->outMax;
    else if (output < this->outMin)
        output = this->outMin;

    return (int16_t)output;
}

void PID::reset(void)
{
    this->integral = 0.0f;
    this->errAnterior = 0;
}

void PID::setGains(float kp, float ki, float kd)
{
    this->kp = kp;
    this->ki = ki;
    this->kd = kd;
}
