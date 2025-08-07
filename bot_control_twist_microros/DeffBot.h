#ifndef DeffBot_h
#define DeffBot_h

#include "motorController.h"
#include <Arduino.h>

class DeffBot{
  private:
    double _w, _r, _maxRPM;
    motorControl M1, M2;
    double W1;
    double W2;
    double x, y, z

  public:
    void init(double w,double r,double maxRPM, 
              u_int8_t pwm_pin_L, u_int8_t ENA_L, u_int8_t ENB_L, u_int8_t ENCODER_A_L, u_int8_t ENCODER_B_L, 
              u_int8_t pwm_pin_R, u_int8_t ENA_R, u_int8_t ENB_R, u_int8_t ENCODER_A_R, u_int8_t ENCODER_B_R, 
              double kp, double ki, double kd, double GR, double PPR){

      M1.init(pwm_pin_L, ENA_L, ENB_L, ENCODER_A_L, ENCODER_B_L, kp, ki, kd, GR, PPR);
      M2.init(pwm_pin_R, ENA_R, ENB_R, ENCODER_A_R, ENCODER_B_R, kp, ki, kd, GR, PPR);

      _w = w;
      _r = r;
      _maxRPM = maxRPM;

      double j[][] = {
        {1/_r      ,      1/_r},
        {-_w/(2*_r), _w/(2*_r)}
      }

      double j_inv[][] = {
        {_r/2, -_w/_r},
        {_r/2,  _w/_r},
      }
    }

    void updateWheel(double u, double r){

      W1 = j_inv[0][0]*u + j_inv[0][1]*r;
      W2 = j_inv[1][0]*u + j_inv[1][1]*r;

      M1.updatetargetRPS(W1);
      M2.updatetargetRPS(W2);
    }

    void update(){
      M1.update();
      M2.update();
    }

    void getWheelSpeeds(double W[2]){
      W[0] = M1.get();
      W[1] = M2.get();
    }
};


#endif