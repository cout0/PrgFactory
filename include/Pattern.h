#pragma once
#include <vector>
#include "Part.h"

class PatternParms;

class Pattern
{
public:
    static void PatternOnPart(Part part, PatternParms *pParms = nullptr);
    static void PatternOnAssembly(std::string instanceName, PartInstance partInst, std::string featureName);
};

class PatternParms
{
public:
    PatternParms();
    virtual std::string GenerateInstruction(Part mParms) = 0;
};

class CirclePatternParms : public PatternParms
{
private:
    int N;
    Point3D center;
    double totalAngle;
    bool isTargetCenter;
    int featureLabel;
    // std::string patternSurface;
    std::string patternRefSurface;
    std::vector<std::string> supressRange;

public:
    CirclePatternParms(
        int N,
        Point3D center,
        double totalAngle,
        bool isTargetCenter,
        int featureLabel, std::string patternRefSurface,
        std::vector<std::string> supressRange = std::vector<std::string>());
    std::string GenerateInstruction(Part part) override;
};

class RectPatternParms : public PatternParms
{
private:
    int NX, NY;
    double DX, DY;
    int featureLabel;
    // std::string patternSurface;
    std::string patternRefSurface;
    std::vector<std::string> supressRange;

public:
    RectPatternParms(
        int NX, double DX, int NY, double DY,
        int featureLabel, std::string patternRefSurface,
        std::vector<std::string> supressRange = std::vector<std::string>());
    std::string GenerateInstruction(Part part) override;
};