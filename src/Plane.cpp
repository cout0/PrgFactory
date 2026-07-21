#include "Plane.h"
#include "CAX.h"

Plane::Plane(Point3D normal, Point3D center):normal(normal), center(center)
{

}

Point3D Plane::GetNormal() const
{
	return this->normal;
}

Point3D Plane::GetCenter() const
{
	return this->center;
}

void Plane::SetNormal(Point3D point)
{
	this->normal = point;
}

void Plane::SetCenter(Point3D point)
{
	this->normal = point;
}
