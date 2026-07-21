#pragma once
#include <string>
#include "Point3D.h"

class Transform
{
private:
    double mat[4][3]; // 成员变量仅声明

public:
    // 构造函数声明
    Transform();
    // 成员函数声明（参数、返回值、const修饰都要和实现一致）
    void SetData(double data, int row, int col);
    double GetData(int row, int col) const;
    Transform Inverse() const;
    void SetIdentity();
    Point3D ApplyTransform(const Point3D point);
    // 修正后的GetMat声明（重点：指针类型要完整）
    const double (*GetMat() const)[3];
};
