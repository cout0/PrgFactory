#pragma once
#include "Part.h"
#include "Assembly.h"
#include "PartDetail.h"

class ConstarinPartData
{
public:
    PartInstance part1;
    PartDetail *detail1;
    PartInstance part2;
    PartDetail *detail2;
};

class Constrain
{
public:
    static void Parallel(ConstarinPartData constrain);
    static void CoincidentCollinear(ConstarinPartData constrain);
    static void Linear(Assembly assembly, ConstarinPartData constrain, Plane dimensionPlane);
    static std::string GetDimensionName(Assembly assembly, int index = -1);
    static bool ModifyLinear(Assembly assembly, std::string dimensionName, double value);
    static void Lock(PartInstance partInst);
};
