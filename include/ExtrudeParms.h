#pragma once
#include <vector>
#include "Part.h"

class ExtrudeParms
{
private:
    // forward & backforward
    // depth数值达到Utils.h中的inf则表示贯穿
    std::pair<double, double> depth;
    Point3D normal;
    std::string action;
    std::string curveRange;

public:
    ExtrudeParms(std::pair<double, double> depth, Point3D normal = {0, 0, 1}, std::string action = "Cut", std::string curveRange = "");
    void SetDepth(std::pair<double, double> depth);
    std::pair<double, double> GetDepth();
    void SetNormal(Point3D normal);
    Point3D GetNormal();
    void SetAction(std::string action);
    std::string GetAction();
    void SetCurveRange(std::string curveRange);
    std::string GetCurveRange();
    std::string ActionToExtrudeIns(bool &isGenerateNewPart);
};
