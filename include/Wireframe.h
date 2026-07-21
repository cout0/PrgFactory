#pragma once
#include <string>

class Wireframe
{
public:
	virtual std::string GenerateInstruction() = 0;
	static std::string GenerateCurveRange(int startLabel, int endLabel);
};

