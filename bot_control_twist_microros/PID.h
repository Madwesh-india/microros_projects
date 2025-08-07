#ifndef PID_h
#define PID_h

class PID{
  private:
    double _kp, _ki, _kd;
    double priError = 0;
    double toError = 0;
    double error;
    double Pvalue;
    double Ivalue;
    double Dvalue;
    double PIDvalue;
    double target;
  public:
    void init(double kp, double ki, double kd, double initialValue);

    void setTarget(double T);

    double update(double current);

    void reset();
};

#endif