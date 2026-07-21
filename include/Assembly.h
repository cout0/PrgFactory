#pragma once
#include <string>
#include "Part.h"
#include "Point3D.h"

class Part;
class PartInstance;

class Assembly
{
private:
    std::string assemblyName;
    std::string binName;
public:
    Assembly(std::string assemblyName, std::string binName="");
    void SetAssemblyName(std::string assemblyName);
    std::string GetAssemblyName();
    void SetBinName(std::string binName);
    std::string GetBinName();
    std::string GetConCatName();
    std::string GetHierarchy(Assembly assembly);
    std::string GetHierarchy(PartInstance partInst);
    // 接受InstanceName和HierarchyNumber
    void SetSupress(std::string assemNode, bool supress=true);
    void SetSupress(std::vector<std::string> assemNodes, bool supress=true);
    bool MoveTo(Assembly assembly, std::string newParent, std::string partPreFix);
    static bool CreateAssembly(Assembly assembly);
    static bool AddAssembly(Assembly parentAssembly, Assembly childAssembly);
    static PartInstance* Assembly::AddPart(Assembly assembly, Part part, std::string instanceName="");
    static bool DeleteAssembly(Assembly assembly);
    // 三个维度同时旋转时可能出错
    static bool ApplyTransform(Assembly assembly, std::string instanceName, Point3D *angleDeg=nullptr, Point3D *moveDistance=nullptr);
};
