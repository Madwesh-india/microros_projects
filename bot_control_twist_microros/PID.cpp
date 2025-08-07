#include "PID.h"


void PID::init(double kp, double ki, double kd, double initialValue){
  _kp = kp;
  _ki = ki;
  _kd = kd;

  target = initialValue;
}

void PID::setTarget(double T){
  target = T;
}

double PID::update(double current){
  error = target - current;

  Pvalue = error * _kp;
  Ivalue = toError * _ki;
  Dvalue = (error - priError) * _kd;
  PIDvalue = Pvalue + Ivalue + Dvalue;

  priError = error;
  toError += error;

  return PIDvalue;
}

void PID::reset(){
  double priError = 0;
  double toError = 0;
}
