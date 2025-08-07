#ifndef motorController_h
#define motorController_h

#include <FunctionalInterrupt.h>
#include "PID.h"
#include <esp32-hal-gpio.h>
#include <esp32-hal-ledc.h>
#include <Arduino.h>

class motorControl{
  private:
    u_int8_t _pwm_pin;
    u_int8_t _ENA, _ENB;
    double _maxRPM;
    long maxPWM;

    u_int8_t _ENCODER_A;
    u_int8_t _ENCODER_B;

    unsigned long previousTime = 0;
    unsigned long currentTime = 0;

    double encoder_RPM = 0;
    double targetRPM = 0;
    double Output = 0;
    double currentDutycycle = 0;

    double _kp = 0;
    double _ki = 0;
    double _kd = 0;

    double _GR;
    double _PPR;
        
    double priError = 0;
    double toError = 0;
    double dt;

    u_int16_t resolution, frequency;

    PID velControl;


  public:
    void init(u_int8_t pwm_pin, u_int8_t ENA, u_int8_t ENB, u_int8_t ENCODER_A, u_int8_t ENCODER_B, double kp, double ki, double kd, double GR, double PPR, double maxRPM);

    void encoder_isr();

    void update();

    void apply(double dutycycle);

    void updatetargetRPM(double set);

    double get();
};



#endif