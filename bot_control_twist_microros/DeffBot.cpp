#include "DeffBot.h"

void DeffBot::init(double w,double r,double maxRPM, 
          u_int8_t ENA_L, u_int8_t ENB_L, u_int8_t ENCODER_A_L, u_int8_t ENCODER_B_L, 
          u_int8_t ENA_R, u_int8_t ENB_R, u_int8_t ENCODER_A_R, u_int8_t ENCODER_B_R, 
          double kp, double ki, double kd, double GR, double PPR){

  M1.init(ENA_L, ENB_L, ENCODER_A_L, ENCODER_B_L, kp, ki, kd, GR, PPR, maxRPM);
  M2.init(ENA_R, ENB_R, ENCODER_A_R, ENCODER_B_R, kp, ki, kd, GR, PPR, maxRPM);

  _w = w;
  _r = r;
  _maxRPM = maxRPM;

  double j[2][2] = {
    {1/_r      ,      1/_r},
    {-_w/(2*_r), _w/(2*_r)}
  };

}

void DeffBot::updateWheel(double u, double r){

  double j_inv[2][2] = {
    {1/_r      ,      1/_r},
    {-_w/(_r), _w/(_r)}
  };

  W1 = j_inv[0][0]*u + j_inv[1][0]*r;
  W2 = j_inv[0][1]*u + j_inv[1][1]*r;

  M1.updatetargetRPS(W1);
  M2.updatetargetRPS(W2);
  
  // Serial.print("W1\t");
  // Serial.print(W1);
  // Serial.print("W2\t");
  // Serial.println(W2);
}

void DeffBot::update(){
  M1.update();
  M2.update();
}

void DeffBot::getWheelSpeeds(double W[2]){
  W[0] = M1.get();
  W[1] = M2.get();
}