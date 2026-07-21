#pragma once
#include "Point3D.h"

class FeatureData
{
private:
    Point3D *direction = nullptr;
public:
    FeatureData();
    void SetDirection(Point3D *direction);
    Point3D* GetDirection();
};
