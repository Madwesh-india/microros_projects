#include "esp32-hal-ledc.h"
#include "motorController.h"


void motorControl::init(u_int8_t pwm_pin, u_int8_t ENA, u_int8_t ENB, u_int8_t ENCODER_A, u_int8_t ENCODER_B, double kp, double ki, double kd, double GR, double PPR, double maxRPM) {
  _pwm_pin = pwm_pin;
  _ENA = ENA;
  _ENB = ENB;

  _ENCODER_A = ENCODER_A;
  _ENCODER_B = ENCODER_B;

  _GR = GR;
  _PPR = PPR;
  _maxRPM = maxRPM;

  resolution = 12;
  frequency = 10000;
  maxPWM = pow(2, resolution) - 1;

  velControl.init(kp, ki, kd, 0.);

  ledcAttach(_pwm_pin, frequency, resolution);
  pinMode(_ENCODER_A, INPUT_PULLUP);
  pinMode(_ENCODER_B, INPUT_PULLUP);
  
  pinMode(_ENA, OUTPUT);
  pinMode(_ENB, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(_ENCODER_A), std::bind(&motorControl::encoder_isr, this), CHANGE);
  previousTime = micros();
}

void motorControl::encoder_isr() {
  int A = digitalRead(_ENCODER_A);
  int B = digitalRead(_ENCODER_B);

  currentTime = micros();

  dt = (currentTime - previousTime);

  encoder_RPS = TWO_PI*1e+6/(_PPR*_GR*dt);
  previousTime = currentTime;

  if ((A == HIGH) != (B == LOW)) {
    encoder_RPS = -encoder_RPS;
  }
}

void motorControl::update(){
  currentDutycycle += velControl.update(encoder_RPS);

  if (currentDutycycle < -1){
    currentDutycycle = -1;
  }
  else if (currentDutycycle > 1){
    currentDutycycle = 1;
  }

  motorControl::apply(currentDutycycle);
}

void motorControl::apply(double dutycycle){
  if (dutycycle > 0){
    ledcwrite(_pwm_pin, dutycycle*maxPWM);
    digitalWrite(_ENA, LOW);
    digitalWrite(_ENB, HIGH);
  }
  else {
    ledcwrite(_pwm_pin, abs(dutycycle)*maxPWM);
    digitalWrite(_ENA, HIGH);
    digitalWrite(_ENB, LOW);
  }
}    

void motorControl::updatetargetRPS(double set){
  if (set < -_maxRPM){
    set = -_maxRPM;
  }
  else if (set > _maxRPM){
    set = _maxRPM;
  }

  velControl.setTarget(set);
}

double motorControl::get(){
  return encoder_RPS;
}