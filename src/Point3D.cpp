#include "Point3D.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>

Point3D::Point3D(double x, double y, double z) : x(x), y(y), z(z)
{
}

void Point3D::SetX(double x)
{
    this->x = x;
}

double Point3D::GetX() const
{
    return this->x;
}

void Point3D::SetY(double y)
{
    this->y = y;
}

double Point3D::GetY() const
{
    return this->y;
}

void Point3D::SetZ(double z)
{
    this->z = z;
}

double Point3D::GetZ() const
{
    return this->z;
}

std::string Point3D::GetStringPoint()
{
    return std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z);
}

bool Point3D::operator==(const Point3D &other) const
{
    return std::fabs(x - other.x) < eps && std::fabs(y - other.y) < eps && std::fabs(z - other.z) < eps;
}

Point3D Point3D::operator-(const Point3D &other) const
{
    return Point3D(x - other.x, y - other.y, z - other.z);
}

Point3D Point3D::operator+(const Point3D &other) const
{
    return Point3D(x + other.x, y + other.y, z + other.z);
}

bool Point3D::IsZero() const
{
    if (fabs(this->x) > eps)
    {
        return false;
    }
    if (fabs(this->y) > eps)
    {
        return false;
    }
    if (fabs(this->z) > eps)
    {
        return false;
    }
    return true;
}

Point3D *Point3D::GetPerpendicularVector()
{
    if (abs(x) > eps)
    {
        return new Point3D(y, -x, 0);
    }
    else if (abs(y) > eps || abs(z) > eps)
    {
        return new Point3D(0, z, -y);
    }
    return nullptr;
}

double Point3D::AngleWithAxis(const Point3D &vec, int idx)
{
    double x = vec.GetX();
    double y = vec.GetY();
    double z = vec.GetZ();

    double len = sqrt(x * x + y * y + z * z);

    // 避免除 0
    if (len < 1e-9)
    {
        return 0.0;
    }

    double cos_angle;

    if (idx == 0)
    {
        cos_angle = x / len;
    }
    if (idx == 1)
    {
        cos_angle = y / len;
    }
    if (idx == 2)
    {
        cos_angle = z / len;
    }

    // 防止浮点误差越界 [-1,1]
    if (cos_angle > 1.0)
        cos_angle = 1.0;
    if (cos_angle < -1.0)
        cos_angle = -1.0;

    return acos(cos_angle) * 180 / PI;
}

void Point3D::RotatePoints(std::vector<Point3D> &points, Point3D center, double angle)
{
    // 1. 将角度转换为弧度（C++的cos/sin函数要求输入弧度）
    double angle_rad = angle * PI / 180.0;
    double cos_theta = cos(angle_rad);
    double sin_theta = sin(angle_rad);

    for (int idx = 0; idx < points.size(); ++idx)
    {
        double x = points[idx].GetX();
        double y = points[idx].GetY();
        // 2. 平移：将旋转中心移到原点，计算待旋转点的相对坐标
        double dx = x - center.GetX();
        double dy = y - center.GetY();

        // 3. 旋转 + 逆平移：应用旋转矩阵并移回原中心
        points[idx].SetX(dx * cos_theta - dy * sin_theta + center.GetX());
        points[idx].SetY(dx * sin_theta + dy * cos_theta + center.GetY());
    }

    return;
}

bool Point3D::IsVectorParallel(const Point3D &vec1, const Point3D &vec2)
{
    if (vec1.IsZero() || vec2.IsZero())
    {
        return true;
    }
    double cross_x = vec1.GetY() * vec2.GetZ() - vec1.GetZ() * vec2.GetY();
    double cross_y = vec1.GetZ() * vec2.GetX() - vec1.GetX() * vec2.GetZ();
    double cross_z = vec1.GetX() * vec2.GetY() - vec1.GetY() * vec2.GetX();

    return (fabs(cross_x) < eps) && (fabs(cross_y) < eps) && (fabs(cross_z) < eps);
}
