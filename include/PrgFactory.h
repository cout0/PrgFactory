#pragma once
#include <iostream>
#include <string>
#include <filesystem>
#include "Utils.h"
#include "Point3D.h"
#include "Wireframe.h"
#include "Circle.h"
#include "Polygon.h"
#include "Part.h"
#include "ExtrudeParms.h"
#include "GrooveParms.h"
#include "Pattern.h"

class PrgFactory
{
private:
    static std::ofstream outFile;
    static std::string GetPrgPath(std::string prgPath = "");

public:
    static void InitPrg(std::string path = "");
    static void WriteToScript(std::string cmdStr);
    static void ExecutePrg(std::string path = "", bool wait = false);
};
