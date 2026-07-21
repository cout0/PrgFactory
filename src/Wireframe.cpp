#include "Wireframe.h"
#include <string>

std::string Wireframe::GenerateCurveRange(int startLabel, int endLabel)
{
    if (startLabel == endLabel)
    {
        return "C" + std::to_string(startLabel);
    }
    return "C" + std::to_string(startLabel) + "-C" + std::to_string(endLabel);
}