#pragma once
#include <vector>
#include <string>

class Point3D
{
private:
    double x, y, z;

public:
    Point3D(double x = 0, double y = 0, double z = 0);
    void SetX(double x);
    double GetX() const;
    void SetY(double y);
    double GetY() const;
    void SetZ(double z);
    double GetZ() const;
    std::string GetStringPoint();
    bool operator==(const Point3D &other) const;
    Point3D operator-(const Point3D &other) const;
    Point3D operator+(const Point3D &other) const;
    bool IsZero() const;
    Point3D *GetPerpendicularVector();
    // 返回向量与 idx 轴的夹角（角度）
    static double AngleWithAxis(const Point3D& vec, int idx=0);
    static void RotatePoints(std::vector<Point3D> &points, Point3D center, double angle);
    static bool IsVectorParallel(const Point3D &vec1, const Point3D &vec2);
};
