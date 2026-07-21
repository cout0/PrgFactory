#pragma once
#include <string>
#include <map>

class Catalog
{
private:
public:
    static bool CopyPartToMainBin(std::string partName, std::string catalogName="*", std::map<std::string, double> *style=nullptr, std::string newName="");
};

