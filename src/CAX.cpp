#include "CAX.h"
#include "PrgFactory.h"
#ifdef OI_MODE
#include <oiigen/OI_Command.hxx>
#include <oicinc/OI_CommandWait.hxx>
#include <oiigen/OI_ErrorCodes.hxx>
#endif // !OI_MODE

void CAX::CleanView()
{
    std::string ins = "K : $\n";

    ins += "K : $/do df\n";
    ins += "K : WBF\n";
    ins += "K : AOO\n";
    ins += "K : V CU ON\n";
    ins += "K : OKAY\n";
    ins += "K : PAAS OF\n";
    ins += "K : ASAS OF\n";
    ins += "K : AA OF\n";
    ins += "K : VB OF\n";
    ins += "K : PAF\n";
    ins += "K : AOO\n";
    ins += "K : OKAY\n";
    ins += "K : ASF\n";
    ins += "K : AOO\n";
    ins += "K : OKAY\n";
    ins += "K : OKAY\n";
    // ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

void CAX::SwitchDesignMode(std::string mode)
{
    std::string ins = "K : $\n";
    if (mode == "Modeler")
    {
        ins += "K : $/ta MM\n";
    }

    if (mode == "Assembly")
    {
        ins += "K : $/ta MA\n";
    }

    // if (mode == "Drafting")
    // {
    //     ins = "K : $/ta MZ\n";
    // }

    // if (mode == "Mechanism Design")
    // {
    //     ins = "K : $/ta MD\n";
    // }

    // if (mode == "Harness Design")
    // {
    //     ins = "K : $/ta HD\n";
    // }

    // if (mode == "Product Modeling")
    // {
    //     ins = "K : $/ta PM\n";
    // }

    // if (mode == "Design")
    // {
    //     ins = "K : $/ta AP\n";
    //     ins += "K : DE\n";
    // }

    // if (mode == "Simulation")
    // {
    //     ins = "K : $/ta AP\n";
    //     ins += "K : SI\n";
    // }

    // if (mode == "Manufacturing")
    // {
    //     ins = "K : $/ta AP\n";
    //     ins += "K : MA\n";
    // }

    // if (mode == "Management")
    // {
    //     ins = "K : $/ta AP\n";
    //     ins += "K : MGT\n";
    // }

    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

bool CAX::PutAway(Part part)
{
    if (part.GetPartName() == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_PartSequence_var parts = pBin->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() > 0)
    {
        OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
        return wServer->PutAway(parts[0]) == 0;
    }
#endif // !OI_MODE
    return false;
}

bool CAX::PutAway(Assembly assembly)
{
    if (assembly.GetAssemblyName() == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(assembly.GetBinName().c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_AssemblySequence_var assems = pBin->GetAssemblies(assembly.GetAssemblyName().c_str(), "*", "*", -1, oiErrorCode);
    if (assems->length() > 0)
    {
        OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
        return wServer->PutAway(assems[0]) == 0;
    }
#endif // !OI_MODE
    return false;
}

bool CAX::GetOnto(Part part)
{
    if (part.GetPartName() == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_PartSequence_var parts = pBin->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() > 0)
    {
        OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
        return wServer->GetOnto(parts[0]) == 0;
    }
#endif // !OI_MODE
    return false;
}

bool CAX::GetOnto(Assembly assembly)
{
    if (assembly.GetAssemblyName() == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(assembly.GetBinName().c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_AssemblySequence_var assems = pBin->GetAssemblies(assembly.GetAssemblyName().c_str(), "*", "*", -1, oiErrorCode);
    if (assems->length() > 0)
    {
        OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
        return wServer->GetOnto(assems[0]) == 0;
    }
#endif // !OI_MODE
    return false;
}

void CAX::CreateRfPlane(Part part, Plane plane)
{

    std::string assocEntity = part.GetPartName(true);
    std::string rfIns = "K : $/cr ref pl\n";
    rfIns += "K : POI\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + plane.GetNormal().GetStringPoint() + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assocEntity + "\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + plane.GetCenter().GetStringPoint() + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::CreateRfPlane(PartInstance partInst, Plane plane)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/cr ref pl\n";
    rfIns += "K : POI\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + plane.GetNormal().GetStringPoint() + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : IN\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + plane.GetCenter().GetStringPoint() + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::CreateRfLineByPoints(Part part, Point3D start, Point3D end)
{
    std::string assocEntity = part.GetPartName(true);
    std::string rfIns = "K : $/cr ref l\n";
    rfIns += "K : POI\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + start.GetStringPoint() + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assocEntity + "\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + end.GetStringPoint() + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::CreateRfLineByAngle(Part part, double angleDeg)
{
    std::string assocEntity = part.GetPartName(true);
    std::string rfIns = "K : $/cr ref l\n";
    rfIns += "K : ANG\n";
    rfIns += "K : " + std::to_string(angleDeg) + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assocEntity + "\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::CreateRfLineByPoints(PartInstance partInst, Point3D start, Point3D end)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/cr ref l\n";
    rfIns += "K : POI\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + start.GetStringPoint() + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : IN\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : KEY\n";
    rfIns += "K : " + end.GetStringPoint() + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::CreateRfLineByAngle(PartInstance partInst, double angleDeg)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/cr ref l\n";
    rfIns += "K : ANG\n";
    rfIns += "K : " + std::to_string(angleDeg) + "\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : IN\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::SwitchRfPlane(Part part, Plane plane)
{
    std::string assocEntity = part.GetPartName(true);
    std::string rfIns = "K : $/w at\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assocEntity + "\n";
    rfIns += "K : RFPL\n";
    rfIns += "K : " + Part::GetRFPlaneName(part, plane, true) + "\n";
    rfIns += "K : DON\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::SwitchRfPlane(Part part, std::string plane)
{
    std::string assocEntity = part.GetPartName(true);
    std::string rfIns = "K : $/w at\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assocEntity + "\n";
    rfIns += "K : RFPL\n";
    rfIns += "K : " + plane + "\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg();
}

void CAX::SwitchRfPlane(PartInstance partInst, std::string plane)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/w at\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : RFPL\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : " + plane + "\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::SwitchSurfacePlane(PartInstance partInst, std::string plane)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/w at\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : S\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : " + plane + "\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::SwitchCoordinateSystemPlane(Part part, std::string csName, std::string planeName)
{
    std::string assocEntity = part.GetPartName(true);
    std::string ins = "K : $/w at\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : CS\n";
    ins += "K : " + csName + "\n";
    ins += "K : " + planeName + "\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

void CAX::SwitchCoordinateSystemPlane(PartInstance partInst, std::string csName, std::string planeName)
{
    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE

    std::string rfIns = "K : $/w at\n";
    rfIns += "K : LAB\n";
    rfIns += "K : " + assemName + "\n";
    rfIns += "K : CS\n";
    rfIns += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    rfIns += "K : " + csName + "\n";
    rfIns += "K : " + planeName + "\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::SwitchWorkPlane()
{
    std::string rfIns = "K : $/w de\n";
    rfIns += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(rfIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::DrawWireframe(Wireframe *wireframe)
{
    if (wireframe == nullptr)
    {
        return;
    }

    PrgFactory::InitPrg();
    std::string drawIns = wireframe->GenerateInstruction();
    PrgFactory::WriteToScript(drawIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::ChangeWireAppearance(Part part, std::string curveName, std::string lineStyle, std::string color, int lineWidth)
{
    std::string assocEntity = part.GetPartName(true);

    std::string ins = "K : $/mo ap\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : C\n";
    if (!curveName.size())
    {
        ins += "K : C" + std::to_string(part.GetLastCurveIndex()) + "\n";
    }
    else
    {
        ins += "K : " + curveName + "\n";
    }
    ins += "K : Don\n";
    ins += "K : Li D\n";
    ins += "K : Okay\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void CAX::ChangeWireAppearance(PartInstance partInst, std::string curveName, std::string lineStyle, std::string color, int lineWidth)
{
    std::string ins = "K : $/mo ap\n";

    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE
    ins += "K : LAB\n";
    ins += "K : " + assemName + "\n";
    ins += "K : C\n";
    ins += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    if (!curveName.size())
    {
        ins += "K : C" + std::to_string(Part(partInst.GetPartName()).GetLastCurveIndex()) + "\n";
    }
    else
    {
        ins += "K : " + curveName + "\n";
    }
    ins += "K : Don\n";
    ins += "K : Li D\n";
    ins += "K : Okay\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void CAX::Extrude(Part part, ExtrudeParms parms, std::string workbenchName)
{
    std::string action = parms.GetAction();

    std::string ins = "K : $\n";;

    std::string curveRange = parms.GetCurveRange();
    if (!workbenchName.size())
    {
        if (curveRange.size())
        {
            if (curveRange == "ALL")
            {
                ins += "K : LAB\n";
                ins += "K : " + part.GetPartName(true) + "\n";
                ins += "K : C\n";
                ins += "K : ALL\n";
                ins += "K : DON\n";
                ins += "K : $/cr x3d\n";
            }
            else
            {
                ins += "K : $/cr x3d\n";
                ins += "K : LAB\n";
                ins += "K : " + part.GetPartName(true) + "\n";
                ins += "K : " + curveRange + "\n";
            }
        }
        else
        {
            ins += "K : $/cr x3d\n";
            ins += "K : LAB\n";
            ins += "K : " + part.GetPartName(true) + "\n";
            ins += "K : C;C" + std::to_string(part.GetLastCurveIndex()) + "\n";
        }
    }
    else
    {
        CAX::SelectAllCurveOnWorkbench(workbenchName);
        ins += "K : $/cr x3d\n";
    }

    ins += "K : DON\n";
    ins += "K : DV AV " + parms.GetNormal().GetStringPoint() + "\n";

    bool isGenerateNewPart;
    ins += parms.ActionToExtrudeIns(isGenerateNewPart);

    std::pair<double, double> depth = parms.GetDepth();
    if (depth.first > eps)
    {
        if (action == "Cut" && depth.first - inf < eps)
        {
            ins += "K : !EL L1M T\n";
        }
        else
        {
            ins += "K : !EL L1K " + std::to_string(depth.first) + "\n";
        }
    }
    if (depth.second > eps)
    {
        if (action == "Cut" && depth.second - inf < eps)
        {
            ins += "K : !EL L2M T\n";
        }
        else
        {
            ins += "K : !EL L2K " + std::to_string(depth.second) + "\n";
        }
    }

    ins += "K : Okay\n";
    if (!isGenerateNewPart && workbenchName.size())
    {
        ins += "K : LAB\n";
        ins += "K : " + part.GetPartName(true) + "\n";
    }
    ins += "K : $ mpos : ; / F PR E\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void CAX::Extrude(PartInstance partInst, ExtrudeParms parms)
{
    std::string action = parms.GetAction();

    std::string ins = "K : $/cr x3d\n";

    std::string assemName;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var assem = wServer->GetAssembly();
    assemName = assem->GetName(oiErrorCode);
#endif // !OI_MODE
    ins += "K : LAB\n";
    ins += "K : " + assemName + "\n";
    ins += "K : C\n";
    ins += "K : " + Assembly(assemName).GetHierarchy(partInst) + "\n";
    std::string curveRange = parms.GetCurveRange();
    if (curveRange.size())
    {
        ins += "K : " + curveRange + "\n";
    }
    else
    {
        ins += "K : C" + std::to_string(Part(partInst.GetPartName()).GetLastCurveIndex()) + "\n";
    }

    ins += "K : DON\n";
    ins += "K : DV AV " + parms.GetNormal().GetStringPoint() + "\n";

    bool isGenerateNewPart;
    ins += parms.ActionToExtrudeIns(isGenerateNewPart);

    std::pair<double, double> depth = parms.GetDepth();
    if (depth.first > eps)
    {
        if (action == "Cut" && depth.first - inf < eps)
        {
            ins += "K : !EL L1M T\n";
        }
        else
        {
            ins += "K : !EL L1K " + std::to_string(depth.first) + "\n";
        }
    }
    if (depth.second > eps)
    {
        if (action == "Cut" && depth.second - inf < eps)
        {
            ins += "K : !EL L2M T\n";
        }
        else
        {
            ins += "K : !EL L2K " + std::to_string(depth.second) + "\n";
        }
    }

    ins += "K : Okay\n";
    ins += "K : $ mpos : ; / F PR E\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void CAX::DrawAndExtrude(Wireframe *wireframe, Part part, ExtrudeParms parms, Plane plane)
{
    CAX::SwitchRfPlane(part, plane);
    CAX::DrawWireframe(wireframe);
    CAX::Extrude(part, parms);
    CAX::SwitchWorkPlane();
}

void CAX::DrawAndExtrude(Wireframe *wireframe, Part part, ExtrudeParms parms, std::string workbenchName)
{
    CAX::DrawWireframe(wireframe);
    CAX::Extrude(part, parms, workbenchName);
}

void CAX::DrawAndExtrude(Wireframe *wireframe, PartInstance partInst, ExtrudeParms parms, Plane *plane)
{
    if (plane != nullptr)
    {
        std::string rfPlaneName = Part::GetRFPlaneName(Part(partInst.GetPartName()), *plane);
        CAX::SwitchRfPlane(partInst, rfPlaneName);
    }
    CAX::DrawWireframe(wireframe);
    CAX::Extrude(partInst, parms);
    CAX::SwitchWorkPlane();
}

void CAX::SelectAllCurveOnWorkbench(std::string workbenchName)
{
    std::string cutIns = "K : $\n";
    cutIns += "K : LAB\n";
    cutIns += "K : " + workbenchName + "\n";
    cutIns += "K : C\n";
    cutIns += "K : ALL\n";
    cutIns += "K : DON\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(cutIns);
    PrgFactory::ExecutePrg("", false);
}

void CAX::Groove(Circle circle, Part part, ExtrudeParms eParms, GrooveParms gParms, std::string workbenchName)
{
    // 1.按照xOy来计算带倒角的挖槽，算出来后进行旋转坐标变换
    // 假设槽平行于x轴, w是槽半宽，l是倒角高度, a是倒角角度
    // l1 = sqrt(r^2 - (w+l)^2)
    // l2 = l1 - l/tan
    // (x0-r, y0+w+l), (x0-r+l1, y0+w+l), (x0-l2, y0+w), (x0+l2, y0+w), (x0+r-l1, y0+w+l), (x0+r, y0+w+l)
    // (x0+r, y0-w-l), (x0+r-l1, y0-w-l), (x0+l2, y0-w), (x0-l2, y0-w), (x0-r+l1, y0-w-l), (x0-r, y0-w-l)
    // (x0-r, y0+w+l)
    double grooveAngle = gParms.GetGrooveAngle();
    double chamferAngle_rad = gParms.GetChamferAngle() * PI / 180.0;
    double r = circle.GetRedius();
    double w = gParms.GetGrooveWidth();
    double l = gParms.GetChamferLength();
    double l1 = std::sqrt(std::pow(r, 2) - std::pow((w + l), 2));
    double l2 = l1 - l / std::tan(chamferAngle_rad);
    double wl = w + l;
    Point3D center = circle.GetCenter();
    double x0 = center.GetX();
    double y0 = center.GetY();
    double z0 = center.GetZ();
    std::vector<Point3D> points({Point3D({x0 - r, y0 + wl, z0}),
                                 Point3D({-l1, y0 + wl, z0}),
                                 Point3D({x0 - l2, y0 + w, z0}),
                                 Point3D({x0 + l2, y0 + w, z0}),
                                 Point3D({l1, y0 + wl, z0}),
                                 Point3D({x0 + r, y0 + wl, z0}),
                                 Point3D({x0 + r, y0 - wl, z0}),
                                 Point3D({l1, y0 - wl, z0}),
                                 Point3D({x0 + l2, y0 - w, z0}),
                                 Point3D({x0 - l2, y0 - w, z0}),
                                 Point3D({-l1, y0 - wl, z0}),
                                 Point3D({x0 - r, y0 - wl, z0}),
                                 Point3D({x0 - r, y0 + wl, z0})});

    // 不倒角就去重
    auto last = std::unique(points.begin(), points.end());
    points.erase(last, points.end());

    // 2. 以圆心为中心点进行旋转坐标变换
    // RotatePoints...
    Point3D::RotatePoints(points, center, gParms.GetGrooveAngle());
    std::cout << std::setprecision(20);
    // for (int idx = 0; idx < points.size(); ++idx)
    //{
    //     std::cout << points[idx].x << ' ' << points[idx].y << ' ' << points[idx].z << '\n';
    // }

    Polygon polygon(points);

    CAX::DrawAndExtrude(&polygon, part, eParms, workbenchName);
}

void CAX::Groove(Circle circle, Part part, ExtrudeParms eParms, GrooveParms gParms, Plane rfPlane)
{
    // 1.按照xOy来计算带倒角的挖槽，算出来后进行旋转坐标变换
    // 假设槽平行于x轴, w是槽半宽，l是倒角高度, a是倒角角度
    // l1 = sqrt(r^2 - (w+l)^2)
    // l2 = l1 - l/tan
    // (x0-r, y0+w+l), (x0-r+l1, y0+w+l), (x0-l2, y0+w), (x0+l2, y0+w), (x0+r-l1, y0+w+l), (x0+r, y0+w+l)
    // (x0+r, y0-w-l), (x0+r-l1, y0-w-l), (x0+l2, y0-w), (x0-l2, y0-w), (x0-r+l1, y0-w-l), (x0-r, y0-w-l)
    // (x0-r, y0+w+l)
    double grooveAngle = gParms.GetGrooveAngle();
    double chamferAngle_rad = gParms.GetChamferAngle() * PI / 180.0;
    double r = circle.GetRedius();
    double w = gParms.GetGrooveWidth();
    double l = gParms.GetChamferLength();
    double l1 = std::sqrt(std::pow(r, 2) - std::pow((w + l), 2));
    double l2 = l1 - l / std::tan(chamferAngle_rad);
    double wl = w + l;
    Point3D center = circle.GetCenter();
    double x0 = center.GetX();
    double y0 = center.GetY();
    double z0 = center.GetZ();
    std::vector<Point3D> points({Point3D({x0 - r, y0 + wl, z0}),
                                 Point3D({-l1, y0 + wl, z0}),
                                 Point3D({x0 - l2, y0 + w, z0}),
                                 Point3D({x0 + l2, y0 + w, z0}),
                                 Point3D({l1, y0 + wl, z0}),
                                 Point3D({x0 + r, y0 + wl, z0}),
                                 Point3D({x0 + r, y0 - wl, z0}),
                                 Point3D({l1, y0 - wl, z0}),
                                 Point3D({x0 + l2, y0 - w, z0}),
                                 Point3D({x0 - l2, y0 - w, z0}),
                                 Point3D({-l1, y0 - wl, z0}),
                                 Point3D({x0 - r, y0 - wl, z0}),
                                 Point3D({x0 - r, y0 + wl, z0})});

    // 不倒角就去重
    auto last = std::unique(points.begin(), points.end());
    points.erase(last, points.end());

    // 2. 以圆心为中心点进行旋转坐标变换
    // RotatePoints...
    Point3D::RotatePoints(points, center, gParms.GetGrooveAngle());
    std::cout << std::setprecision(20);
    // for (int idx = 0; idx < points.size(); ++idx)
    //{
    //     std::cout << points[idx].x << ' ' << points[idx].y << ' ' << points[idx].z << '\n';
    // }

    Polygon polygon(points);

    CAX::DrawAndExtrude(&polygon, part, eParms, rfPlane);
}
