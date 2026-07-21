#pragma once
#include "Circle.h"
#include "Polygon.h"
#include "Wireframe.h"
#include "Part.h"
#include "ExtrudeParms.h"
#include "GrooveParms.h"
#include "Pattern.h"

class CAX
{
private:
public:
    static void CleanView();
    static void SwitchDesignMode(std::string mode="Modeler");
    static bool PutAway(Part part);
    static bool PutAway(Assembly assembly);
    static bool GetOnto(Part part);
    static bool GetOnto(Assembly assembly);
    static void CreateRfPlane(Part part, Plane plane);
    static void CreateRfPlane(PartInstance partInst, Plane plane);
    static void CreateRfLineByPoints(Part part, Point3D start, Point3D end);
    static void CreateRfLineByAngle(Part part, double angleDeg);
    static void CreateRfLineByPoints(PartInstance partInst, Point3D start, Point3D end);
    static void CreateRfLineByAngle(PartInstance partInst, double angleDeg);
    static void SwitchRfPlane(Part part, Plane plane);
    static void SwitchRfPlane(Part part, std::string plane);
    static void SwitchRfPlane(PartInstance partInst, std::string plane);
    static void SwitchSurfacePlane(PartInstance partInst, std::string plane);
    static void SwitchCoordinateSystemPlane(Part part, std::string csName, std::string planeNam="XY");
    static void SwitchCoordinateSystemPlane(PartInstance partInst, std::string csName, std::string planeNam="XY");
    static void SwitchWorkPlane();
    static void DrawWireframe(Wireframe* wireframe);
    static void ChangeWireAppearance(Part part, std::string curveName, std::string lineStyle, std::string color="", int lineWidth=0);
    static void ChangeWireAppearance(PartInstance partInst, std::string curveName, std::string lineStyle, std::string color="", int lineWidth=0);
    static void Extrude(Part part, ExtrudeParms parms, std::string workbenchName="");
    static void Extrude(PartInstance partInst, ExtrudeParms parms);
    static void DrawAndExtrude(Wireframe* wireframe, Part part, ExtrudeParms parms, Plane plane);
    static void DrawAndExtrude(Wireframe* wireframe, Part part, ExtrudeParms parms, std::string workbenchName="");
    static void DrawAndExtrude(Wireframe* wireframe, PartInstance partInst, ExtrudeParms parms, Plane* plane=nullptr);
    static void SelectAllCurveOnWorkbench(std::string workbenchName="Workbench_wireframe");
    static void Groove(Circle circle, Part part, ExtrudeParms exParms, GrooveParms gParms, std::string workbenchName="Workbench_wireframe");
    static void Groove(Circle circle, Part part, ExtrudeParms exParms, GrooveParms gParms, Plane rfPlane);
};
