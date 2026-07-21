#include "GrooveParms.h"

GrooveParms::GrooveParms(double grooveAngle, double grooveWidth, double chamferAngle, double chamferLength) :
    grooveAngle(grooveAngle),
    grooveWidth(grooveWidth),
    chamferAngle(chamferAngle),
    chamferLength(chamferLength)
{

}

void GrooveParms::SetGrooveAngle(double grooveAngle)
{ 
    this->grooveAngle = grooveAngle;
}

void GrooveParms::SetGrooveWidth(double grooveWidth)
{
    this->grooveWidth = grooveWidth;
}

void GrooveParms::SetChamferAngle(double chamferAngle)
{
    this->chamferAngle = chamferAngle;
}

void GrooveParms::SetChamferLength(double chamferLength)
{
    this->chamferLength = chamferLength;
}

double GrooveParms::GetGrooveAngle()
{
    return this->grooveAngle;
}

double GrooveParms::GetGrooveWidth()
{
    return this->grooveWidth;
}

double GrooveParms::GetChamferAngle()
{
    return this->chamferAngle;
}

double GrooveParms::GetChamferLength()
{
    return this->chamferLength;
}
