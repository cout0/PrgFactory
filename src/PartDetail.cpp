#include "PartDetail.h"

void PartDetail::SetName(std::string name)
{
    this->name = name;
}

std::string PartDetail::GetName()
{
    return this->name;
}

std::string PartVertex::GetTypeString()
{
    return "V";
}

std::string PartCenterPoint::GetTypeString()
{
    return "CP";
}

std::string PartCenterLine::GetTypeString()
{
    return "CL";
}

std::string PartReferenceLine::GetTypeString()
{
    return "RFAX";
}

std::string PartEdge::GetTypeString()
{
    return "E";
}

std::string PartPoint::GetTypeString()
{
    return "P";
}

std::string PartSurface::GetTypeString()
{
    return "S";
}

std::string PartReferencePlane::GetTypeString()
{
    return "RFPL";
}