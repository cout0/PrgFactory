#pragma once
#include <string>
#include <array>
#include "Assembly.h"
#include "Plane.h"
#include "FeatureData.h"
#include "Transform.h"

class Assembly;

class Part
{
private:
    std::string partName;
    std::string binName;

public:
    Part(std::string partName = "Part1", std::string binName = "*");
    // std::string workBenchName;
    int GetLastCurveIndex(bool needProbe = false);

    void SetPartName(std::string partName);
    std::string GetPartName(bool concatBinName = false);

    void SetBinName(std::string binName);
    std::string GetBinName();

    void SetWorkbenchName(std::string workbenchName);
    std::string GetWorkbenchName();

    // 获取Feature，path用LR表示二叉查找路径，起点为根节点，为空表示查找根节点，默认查找根的右结点
    int GetFeatureLabel(std::string path = "R", FeatureData *fData = nullptr);

    static std::string GetRFPlaneName(Part part, Plane plane, bool autoCreate = false, Transform *transform = nullptr);
    static std::string GetParallelSurfaceName(Part part, Point3D normal);

    static std::string GetRFLineName(Part part, Point3D start, Point3D end, Transform *transform = nullptr);

    // 获取沿着轴向量最顶端的平面
    static std::string GetAxisTopSurfaceName(Part part, Point3D normal, bool normalIsReverse = false);
    // 获取沿着轴向量最底端的平面
    static std::string GetAxisButtomSurfaceName(Part part, Point3D normal, bool normalIsReverse = false);

    // 获取指定点所在的中心线，如果不在绝对参考系下，需要传入Transform矩阵表示当前的参考系
    static std::string GetCenterLine(Part part, Point3D *point = nullptr, Transform *transform = nullptr);
    static Point3D *GetRFPoint(Part part, std::string pointName);
    static Point3D *GetCenterPoint(Part part, int pointLabel);
    static void MoveTo(Part part, Point3D distance);
    static void Rotate(Part part, Point3D pivot, Point3D direct, double angleDeg);
    static bool ApplyTransform(Part part, std::array<double, 3> *angleDeg = nullptr, std::array<double, 3> *moveDistance = nullptr);
    static void CreateCoordinateSystemByRFPlane(Part part, std::string planeName, std::string csName = "", Point3D *X = nullptr, Point3D *Y = nullptr, Point3D *Z = nullptr);
    static Transform *GetTransformOfCoordinateSystem(Part part, std::string csName);
    static bool CreateCartesianCoordinateSystem(Part part, std::string name, std::array<double, 3> *angleDeg = nullptr, std::array<double, 3> *moveDistance = nullptr);
    static void DeleteCoordinateSystem(Part part, std::string name);
};

class PartInstance
{
private:
    std::string partName;
    std::string assemblyName;

public:
    PartInstance(Part part, Assembly *assembly = nullptr);
    PartInstance(std::string partName = "Part1", std::string assemblyName = "*");

    void SetPartName(std::string partName);
    std::string GetPartName();

    void SetAssemblyName(std::string assemblyName);
    std::string GetAssemblyName();

    std::string GetConcatName();

    int GetLastCurveIndex(bool needProbe = false);

    // 接受InstanceName和HierarchyNumber
    static void CutInstances(PartInstance cutter, std::vector<std::string> instsToBeCut);
};
