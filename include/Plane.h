#pragma once
#include "Point3D.h"
#include "Transform.h"

class Plane
{
private:
    Point3D normal;
    Point3D center;
public:
    Plane(Point3D normal, Point3D center=Point3D(0,0,0));
    Point3D GetNormal() const;
    Point3D GetCenter() const;
    void SetNormal(Point3D point);
    void SetCenter(Point3D point);
};
