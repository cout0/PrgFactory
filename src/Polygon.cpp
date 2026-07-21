#include "Polygon.h"

Polygon::Polygon(std::vector<Point3D> points) : points(points)
{
}

void Polygon::SetPoints(std::vector<Point3D> points)
{
    this->points = points;
}

std::vector<Point3D> Polygon::GetPoints()
{
    return this->points;
}

void Polygon::InsertPoint(Point3D Point3D, int idx)
{
    int idx_fixed = idx;
    if (idx == -1 || idx_fixed > points.size())
        idx_fixed = this->points.size();
    this->points.insert(this->points.begin() + idx, Point3D);
}

void Polygon::DelePoints(int idx, int length)
{
    this->points.erase(this->points.begin() + idx, this->points.begin() + idx + length);
}

std::string Polygon::GenerateInstruction()
{
    std::string instructions = "K : $/cr m3 l\n";
    instructions += "K : PP\n";
    instructions += "K : KEY\n";
    std::vector<Point3D> points = this->GetPoints();
    for (int idx = 0; idx < points.size(); ++idx)
    {
        instructions += "K : " + points[idx].GetStringPoint() + "\n";
    }
    instructions += "K : DON\n";
    instructions += "K : $\n";
    return instructions;
}
