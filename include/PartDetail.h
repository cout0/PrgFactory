#pragma once
#include "Point3D.h"
#include <string>

class PartDetail
{
private:
    std::string name;

public:
    PartDetail(std::string name) : name(name) {};
    void SetName(std::string name);
    std::string GetName();
    virtual std::string GetTypeString() = 0;
};

class PartVertex : public PartDetail
{
public:
    PartVertex(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartCenterPoint : public PartDetail
{
public:
    PartCenterPoint(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartCenterLine : public PartDetail
{
public:
    PartCenterLine(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartReferenceLine : public PartDetail
{
public:
    PartReferenceLine(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartEdge : public PartDetail
{
public:
    PartEdge(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartPoint : public PartDetail
{
public:
    PartPoint(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartSurface : public PartDetail
{
public:
    PartSurface(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};

class PartReferencePlane : public PartDetail
{
public:
    PartReferencePlane(std::string name) : PartDetail(name) {};
    std::string GetTypeString() override;
};
