#pragma once
#include <vector>
#include "Point3D.h"
#include "Wireframe.h"

class Polygon :
    public Wireframe
{
private:
    std::vector<Point3D> points;
public:
    Polygon(std::vector<Point3D> points);
    void SetPoints(std::vector<Point3D> points);
    std::vector<Point3D> GetPoints();
    void InsertPoint(Point3D Point3D, int idx = -1);
    void DelePoints(int idx, int length = 1);
    std::string GenerateInstruction() override;
};

