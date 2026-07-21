#include "Circle.h"

Circle::Circle(Point3D center, double redius) : center(center), redius(redius)
{
}

void Circle::SetCenter(Point3D center)
{
    this->center = center;
}

Point3D Circle::GetCenter()
{
    return this->center;
}

void Circle::SetRedius(double redius)
{
    this->redius = redius;
}

double Circle::GetRedius()
{
    return this->redius;
}

std::string Circle::GenerateInstruction()
{
    std::string instructions = "K : $/cr m3 c\n";
    instructions += "K : R\n";
    instructions += "K : KEY\n";
    instructions += "K : " + center.GetStringPoint() + "\n";
    instructions += "K : " + std::to_string(this->redius) + "\n";
    instructions += "K : DON\n";
    instructions += "K : $\n";
    return instructions;
}
