#pragma once
#include "Point3D.h"
#include "Wireframe.h"

class Circle :
    public Wireframe
{
private:
    Point3D center;
    double redius;
public:
    Circle(Point3D center, double redius);
    void SetCenter(Point3D center);
    Point3D GetCenter();
    void SetRedius(double redius);
    double GetRedius();
    std::string GenerateInstruction() override;
};

