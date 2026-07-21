#pragma once
class GrooveParms
{
private:
    double grooveAngle;
    double grooveWidth;
    double chamferAngle;
    double chamferLength;
public:
    GrooveParms(double grooveAngle, double grooveWidth, double chamferAngle, double chamferLength);
    void SetGrooveAngle(double grooveAngle);
    void SetGrooveWidth(double grooveWidth);
    void SetChamferAngle(double chamferAngle);
    void SetChamferLength(double chamferLength);
    double GetGrooveAngle();
    double GetGrooveWidth();
    double GetChamferAngle();
    double GetChamferLength();
};

