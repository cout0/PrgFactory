#include "ExtrudeParms.h"

ExtrudeParms::ExtrudeParms(std::pair<double, double> depth, Point3D normal, std::string action, std::string curveRange) : depth(depth),
                                                                                                  normal(normal),
                                                                                                  action(action),
                                                                                                  curveRange(curveRange)
{
}

void ExtrudeParms::SetDepth(std::pair<double, double> depth)
{
    this->depth = depth;
}

std::pair<double, double> ExtrudeParms::GetDepth()
{
    return this->depth;
}

void ExtrudeParms::SetNormal(Point3D normal)
{
    this->normal = normal;
}

Point3D ExtrudeParms::GetNormal()
{
    return this->normal;
}

void ExtrudeParms::SetAction(std::string action)
{
    this->action = action;
}

std::string ExtrudeParms::GetAction()
{
    return this->action;
}

void ExtrudeParms::SetCurveRange(std::string curveRange)
{
    this->curveRange = curveRange;
}

std::string ExtrudeParms::GetCurveRange()
{
    return this->curveRange;
}

std::string ExtrudeParms::ActionToExtrudeIns(bool &isGenerateNewPart)
{
    std::string action = this->action;
    isGenerateNewPart = false;
    if (action == "Join")
    {
        return "K : !CO BM J\n";
    }
    if (action == "Cut")
    {
        return "K : !CO BM C\n";
    }
    if (action == "Intersect")
    {
        return "K : !CO BM I\n";
    }
    if (action == "New Part")
    {
        isGenerateNewPart = true;
        return "K : !CO BM N\n";
    }
    if (action == "Split Surface")
    {
        return "K : !CO BM S\n";
    }
    if (action == "Partition")
    {
        return "K : !CO BM P\n";
    }
    if (action == "Add")
    {
        return "K : !CO BM D\n";
    }
    if (action == "Join Partition")
    {
        return "K : !CO BM O\n";
    }
    if (action == "Cut Add")
    {
        return "K : !CO BM T\n";
    }
    if (action == "Add Partition")
    {
        return "K : !CO BM W\n";
    }
    if (action == "Trim")
    {
        return "K : !CO BM X\n";
    }
    return "";
}