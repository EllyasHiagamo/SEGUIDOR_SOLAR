#ifndef PID_H
#define PID_H

#include <stdint.h>

class PID
{
private:
    float kp, ki, kd;
    float integral;
    int16_t errAnterior;
    float outMin, outMax;

public:
    /***
     * @brief cria um controlador PID
     * @param kp ganho proporcional
     * @param ki ganho integral
     * @param kd ganho derivativo
     * @param outMin valor mínimo da saída (ex: -127)
     * @param outMax valor máximo da saída (ex: 127)
     */
    PID(float kp, float ki, float kd, float outMin, float outMax);

    /***
     * @brief calcula a saída do PID (com anti-windup na integral)
     * @param error erro atual (setpoint - medida)
     * @param dt tempo desde a última chamada, em segundos (deve ser > 0)
     * @return saída limitada entre outMin e outMax
     */
    int16_t compute(int16_t error, float dt);

    /***
     * @brief zera a integral e o erro anterior
     */
    void reset(void);

    /***
     * @brief altera os ganhos do controlador
     */
    void setGains(float kp, float ki, float kd);
};

#endif
