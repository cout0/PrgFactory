#include "FeatureData.h"

FeatureData::FeatureData()
{
    this->direction = nullptr;
}

void FeatureData::SetDirection(Point3D *direction)
{
    this->direction = direction;
}

Point3D* FeatureData::GetDirection()
{
    return this->direction;
}

