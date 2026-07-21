#include <algorithm>
#include "Part.h"
#include "CAX.h"
#include "Utils.h"
#include "PrgFactory.h"
#ifdef OI_MODE
#include <oicinc/OI_Connect.hxx>
#include <oiigen/OI_ErrorCodes.hxx>
#include <oiigen/OI_StandardFeature.hxx>
#include <oiigen/OI_AnalyticSurface.hxx>
#include <oicinc/OI_Trnsfrm.hxx>
#endif // !OI_MODE

Part::Part(std::string partName, std::string binName) : partName(partName), binName(binName)
{
}

int Part::GetLastCurveIndex(bool needProbe)
{
    int lastCurveIndex = 0;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(this->partName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_FeatureModel_var feaModel = oiPart->GetPartModel();
    if (needProbe)
    {
        std::string instructions = "";

        OI_NURBSFactory_var nurbsFactory = oiServer->GetNURBSFactory();
        OI_NURBSFactory::CurveParametersSequence curveParms;
        curveParms.length(1);
        OI_NURBSFactory::LineParameters lineParms;
        lineParms.startPoint = OI_3DPoint{0, 0, 0};
        lineParms.endPoint = OI_3DPoint{1, 1, 1};
        curveParms[0UL].line(lineParms);

        OI_RepairedActionsSequence_var repairActs;
        OI_ErrorLocationSequence_var errorLocSeq;
        OI_CurveSequence_var curves = nurbsFactory->CreateCurves(curveParms, repairActs, errorLocSeq);
        OI_Curve_var probeCurve = curves[0];
        OI_WFCurve_var probeWFCurve = oiPart->CreateWFCurve(nullptr, nullptr, probeCurve);

        lastCurveIndex = probeWFCurve->GetLabel() + 1;

        instructions = "K : $/de\n";
        instructions += "K : LAB\n";
        instructions += "K : " + this->GetPartName(true) + "\n";
        instructions += "K : C\n";
        instructions += "K : C" + std::to_string(probeWFCurve->GetLabel()) + "\n";
        instructions += "K : DON\n";
        instructions += "K : Y\n";
        instructions += "K : $\n";
        PrgFactory::InitPrg();
        PrgFactory::WriteToScript(instructions);
        PrgFactory::ExecutePrg();
    }
    else
    {
        OI_WFCurveSequence_var curves = feaModel->GetAllWFCurves(oiErrorCode);
        for (int idx = 0; idx < curves->length(); ++idx)
        {
            lastCurveIndex = std::max(lastCurveIndex, (int)curves[idx]->GetLabel());
        }
    }
#endif // !OI_MODE
    return lastCurveIndex;
}

void Part::SetPartName(std::string partName)
{
    this->partName = partName;
}

std::string Part::GetPartName(bool concatBinName)
{
    if (!concatBinName || this->binName == "*")
    {
        return this->partName;
    }
    return this->partName + ":;," + this->binName;
}

void Part::SetBinName(std::string binName)
{
    this->binName = binName;
}

std::string Part::GetBinName()
{
    return this->binName;
}

/*
 * @brief 判断由点和法向量定义的平面是否在平面 ax+by+cz+d=0 上
 * @param a 目标平面系数
 * @param b 目标平面系数
 * @param c 目标平面系数
 * @param d 目标平面系数
 * @param P0 待判定平面上的点 (x0,y0,z0)
 * @param n2 待判定平面的法向量 (A,B,C)
 * @return bool 平面是否重合
 */
int Part::GetFeatureLabel(std::string path, FeatureData *fData)
{
    int label = 0;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(this->partName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_HistoryTree_var oiTree = oiPart->GetHistoryTree();
    OI_FeatureNode_var oiNode = oiTree->GetRootNode();
    for (int idx = 0; idx < path.size(); ++idx)
    {
        if (std::toupper(path[idx]) == 'L')
        {
            oiNode = oiNode->GetLeftChild(oiErrorCode);
        }
        else
        {
            oiNode = oiNode->GetRightChild(oiErrorCode);
        }

        if (CORBA::is_nil(oiNode))
        {
            break;
        }
    }
    if (!CORBA::is_nil(oiNode))
    {
        label = oiNode->GetLabel();
    }
    if (fData != nullptr &&
        oiNode->GetNodeType(oiErrorCode) == OI_FeatureNode::NodeType::E_Extrude)
    {
        OI_Extrude_var extrude = OI_Extrude::_narrow(oiNode);
        OI_Vector_var normal = extrude->GetDirection(oiErrorCode);
        fData->SetDirection(new Point3D(normal->i, normal->j, normal->k));
    }
#endif // !OI_MODE
    return label;
}

std::string Part::GetRFPlaneName(Part part, Plane plane, bool autoCreate, Transform *transform)
{
#ifdef OI_MODE
    double a, b, c, d;
    double A, B, C;
    double x0, y0, z0;
    A = plane.GetNormal().GetX();
    B = plane.GetNormal().GetY();
    C = plane.GetNormal().GetZ();
    x0 = plane.GetCenter().GetX();
    y0 = plane.GetCenter().GetY();
    z0 = plane.GetCenter().GetZ();
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_PartSequence_var parts = bins[0]->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_RefPlaneSequence_var rfPlanes = oiPart->GetAllReferencePlanes(oiErrorCode);
    for (int idx = 0; idx < rfPlanes->length(); ++idx)
    {
        OI_RefPlane_var rfPlane = rfPlanes[idx];
        OI_Plane_var oiPlane = rfPlane->GetPlaneEquation(oiErrorCode);
        a = oiPlane->a;
        b = oiPlane->b;
        c = oiPlane->c;
        d = oiPlane->d;
        if (transform != nullptr)
        {
            Point3D tmp(a, b, c);
            tmp = transform->ApplyTransform(tmp);
            const double (*mat)[3] = transform->GetMat();
            d = 1000 * (d - a * mat[3][0] - b * mat[3][1] - c * mat[3][2]);
            a = tmp.GetX();
            b = tmp.GetY();
            c = tmp.GetZ();
        }
        // 条件1：法向量平行（叉乘各分量的绝对值小于eps）
        bool isNormalParallel = (fabs(a * B - b * A) < eps) &&
                                (fabs(b * C - c * B) < eps) &&
                                (fabs(c * A - a * C) < eps);
        if (!isNormalParallel)
        {
            continue;
        }

        // 条件2：法向量同向（点积大于eps，确保不是反向平行）
        double dotProduct = a * A + b * B + c * C; // 法向量点积
        bool isNormalSameDirection = (dotProduct > eps);
        if (!isNormalSameDirection)
        {
            continue;
        }

        // 条件3：点P0在目标平面上
        bool isPointOnPlane = fabs(a * x0 + b * y0 + c * z0 + d) < eps;
        if (!isPointOnPlane)
        {
            continue;
        }
        return std::string(rfPlane->GetName(oiErrorCode));
    }
#endif // !OI_MODE
    if (!autoCreate)
    {
        return "";
    }

    CAX::CreateRfPlane(part, plane);
    return Part::GetRFPlaneName(part, plane);
}

std::string Part::GetParallelSurfaceName(Part part, Point3D normal)
{
#ifdef OI_MODE
    double a, b, c;
    double A, B, C;
    A = normal.GetX();
    B = normal.GetY();
    C = normal.GetZ();
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_PartSequence_var parts = bins[0]->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_FaceSequence_var faces = oiPart->GetPartModel()->GetAllFaces(oiErrorCode);

    for (int idx = 0; idx < faces->length(); ++idx)
    {
        OI_Surface_var surface = faces[idx]->GetSurface();
        if (surface->GetObjectType() == OI_Root::E_PlanarSurface)
        {
            OI_PlanarSurface_var planarSurface = OI_PlanarSurface::_narrow(surface);
            OI_Plane_var plane = planarSurface->GetPlaneEquation(oiErrorCode);
            a = plane->a;
            b = plane->b;
            c = plane->c;
            // 法向量平行（叉乘各分量的绝对值小于eps）
            bool isNormalParallel = (fabs(a * B - b * A) < eps) &&
                                    (fabs(b * C - c * B) < eps) &&
                                    (fabs(c * A - a * C) < eps);
            if (!isNormalParallel)
            {
                continue;
            }
            // 不能获取plane的label，他会递增，似乎在NURBS里面不断新建
            return "F" + std::to_string(faces[idx]->GetLabel());
        }
    }
#endif // !OI_MODE
    return "";
}

std::string Part::GetRFLineName(Part part, Point3D start, Point3D end, Transform *transform)
{
    std::string name = "";
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_PartSequence_var parts = bins[0]->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_RefLineSequence_var lines = oiPart->GetAllReferenceLines(oiErrorCode);

    for (int idx = 0; idx < lines->length(); ++idx)
    {
        OI_Line line = lines[idx]->GetLineEquation(oiErrorCode);
        Point3D lineStart = Point3D(1000 * line.start.x, 1000 * line.start.y, 1000 * line.start.z);
        Point3D lineEnd = Point3D(1000 * line.end.x, 1000 * line.end.y, 1000 * line.end.z);
        if (transform != nullptr)
        {
            lineStart = transform->ApplyTransform(lineStart);
            lineEnd = transform->ApplyTransform(lineEnd);
        }
        if (Point3D::IsVectorParallel(lineStart - start, lineEnd - start) && Point3D::IsVectorParallel(lineStart - end, lineEnd - end))
        {
            name = lines[idx]->GetName(oiErrorCode);
            return name;
        }
    }
#endif // !OI_MODE
    return name;
}

std::string Part::GetAxisTopSurfaceName(Part part, Point3D normal, bool normalIsReverse)
{
    if (normalIsReverse)
    {
        return Part::GetAxisButtomSurfaceName(part, normal, false);
    }
#ifdef OI_MODE
    double a, b, c, d;
    double A, B, C;
    A = normal.GetX();
    B = normal.GetY();
    C = normal.GetZ();
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_PartSequence_var parts = bins[0]->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_FaceSequence_var faces = oiPart->GetPartModel()->GetAllFaces(oiErrorCode);

    bool first = true;
    std::string surfaceName;
    double tmax = 0;
    for (int idx = 0; idx < faces->length(); ++idx)
    {
        OI_Surface_var surface = faces[idx]->GetSurface();
        if (surface->GetObjectType() == OI_Root::E_PlanarSurface)
        {
            OI_PlanarSurface_var planarSurface = OI_PlanarSurface::_narrow(surface);
            OI_Plane_var plane = planarSurface->GetPlaneEquation(oiErrorCode);
            a = plane->a;
            b = plane->b;
            c = plane->c;
            d = plane->d;

            if (!Point3D::IsVectorParallel(normal, Point3D(a, b, c)))
            {
                continue;
            }

            // 得到向量的参数t，表示轴向距离
            double denominator = a * normal.GetX() + b * normal.GetY() + c * normal.GetZ();
            double t = -d / denominator;

            if (first)
            {
                first = false;
                tmax = t;
                surfaceName = "F" + std::to_string(faces[idx]->GetLabel());
                continue;
            }
            if (t > tmax)
            {
                tmax = t;
                surfaceName = "F" + std::to_string(faces[idx]->GetLabel());
            }
        }
    }
    return surfaceName;
#endif // !OI_MODE
    return "";
}

std::string Part::GetAxisButtomSurfaceName(Part part, Point3D normal, bool normalIsReverse)
{
    if (normalIsReverse)
    {
        return Part::GetAxisTopSurfaceName(part, normal, false);
    }
#ifdef OI_MODE
    double a, b, c, d;
    double A, B, C;
    A = normal.GetX();
    B = normal.GetY();
    C = normal.GetZ();
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_PartSequence_var parts = bins[0]->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_FaceSequence_var faces = oiPart->GetPartModel()->GetAllFaces(oiErrorCode);

    bool first = true;
    std::string surfaceName;
    double tmin = 0;
    for (int idx = 0; idx < faces->length(); ++idx)
    {
        OI_Surface_var surface = faces[idx]->GetSurface();
        if (surface->GetObjectType() == OI_Root::E_PlanarSurface)
        {
            OI_PlanarSurface_var planarSurface = OI_PlanarSurface::_narrow(surface);
            OI_Plane_var plane = planarSurface->GetPlaneEquation(oiErrorCode);
            a = plane->a;
            b = plane->b;
            c = plane->c;
            d = plane->d;

            if (!Point3D::IsVectorParallel(normal, Point3D(a, b, c)))
            {
                continue;
            }

            // 得到向量的参数t，表示轴向距离
            double denominator = a * normal.GetX() + b * normal.GetY() + c * normal.GetZ();
            if (fabs(denominator) < eps)
            {
                continue;
            }

            double t = -d / denominator;

            if (first)
            {
                first = false;
                tmin = t;
                surfaceName = "F" + std::to_string(faces[idx]->GetLabel());
                continue;
            }
            if (t < tmin)
            {
                tmin = t;
                surfaceName = "F" + std::to_string(faces[idx]->GetLabel());
            }
        }
    }
    return surfaceName;
#endif // !OI_MODE
    return "";
}

std::string Part::GetCenterLine(Part part, Point3D *point, Transform *transform)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return nullptr;
    }
    OI_Part_var oiPart = parts[0];
    OI_CenterLineSequence_var lineSeq = oiPart->GetPartModel()->GetAllCenterLines(oiErrorCode);
    if (lineSeq->length() < 1)
    {
        return "";
    }

    if (point == nullptr)
    {
        return "CL" + std::to_string(lineSeq[0]->GetLabel());
    }

    for (int idx = 0; idx < lineSeq->length(); ++idx)
    {
        OI_CenterPointSequence_var cPoints = lineSeq[idx]->GetCenterPoints(oiErrorCode);
        OI_3DPoint_var cp1 = cPoints[0]->GetPoint(oiErrorCode);
        OI_3DPoint_var cp2 = cPoints[1]->GetPoint(oiErrorCode);
        Point3D vec1(1000 * cp1->x, 1000 * cp1->y, 1000 * cp1->z);
        Point3D vec2(1000 * cp2->x, 1000 * cp2->y, 1000 * cp2->z);
        if (transform != nullptr)
        {
            vec1 = transform->ApplyTransform(vec1);
            vec2 = transform->ApplyTransform(vec2);
        }

        vec1 = vec1 - *point;
        vec2 = vec2 - *point;

        if (Point3D::IsVectorParallel(vec1, vec2))
        {
            return "CL" + std::to_string(lineSeq[idx]->GetLabel());
        }
    }
#endif // !OI_MODE
    return nullptr;
}

Point3D *Part::GetRFPoint(Part part, std::string pointName)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return nullptr;
    }
    OI_Part_var oiPart = parts[0];
    OI_RefPoint_var rfP = oiPart->GetReferencePoint(pointName.c_str());
    if (CORBA::is_nil(rfP))
    {
        return nullptr;
    }
    OI_3DPoint_var p3 = rfP->GetPointCoordinates(oiErrorCode);
    return new Point3D(1000 * p3->x, 1000 * p3->y, 1000 * p3->z);
#endif // !OI_MODE
    return nullptr;
}

Point3D *Part::GetCenterPoint(Part part, int pointLabel)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return nullptr;
    }
    OI_Part_var oiPart = parts[0];
    OI_CenterPoint_var cp = oiPart->GetPartModel()->GetCenterPoint(pointLabel);
    if (CORBA::is_nil(cp))
    {
        return nullptr;
    }
    OI_3DPoint_var p3 = cp->GetPoint(oiErrorCode);
    return new Point3D(1000 * p3->x, 1000 * p3->y, 1000 * p3->z);
#endif // !OI_MODE
    return nullptr;
}

void Part::MoveTo(Part part, Point3D distance)
{
    std::string assocEntity = part.GetPartName(true);

    std::string ins = "K : $\n";
    ins += "K : $/or mo\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : PT\n";
    ins += "K : DON\n";
    ins += "K : KEY\n";
    ins += "K : " + distance.GetStringPoint() + "\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

void Part::Rotate(Part part, Point3D pivot, Point3D direct, double angleDeg)
{
    std::string assocEntity = part.GetPartName(true);

    std::string ins = "K : $\n";
    ins += "K : $/or r\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : Part\n";
    ins += "K : DON\n";
    ins += "K : KEY\n";
    ins += "K : " + pivot.GetStringPoint() + "\n";
    ins += "K : V\n";
    ins += "K : KEY\n";
    ins += "K : " + direct.GetStringPoint() + "\n";
    ins += "K : Y\n";
    ins += "K : " + std::to_string(angleDeg) + "\n";
    ins += "K : DON\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

bool Part::ApplyTransform(Part part, std::array<double, 3> *angleDeg, std::array<double, 3> *moveDistance)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return false;
    }
    OI_Part_var oiPart = parts[0];
    OI_Transform T;
    OI_Transform_SetIdentity(T);
    if (angleDeg != nullptr)
    {
        OI_Transform_RotateAboutX(T, angleDeg->at(0));
        OI_Transform_RotateAboutY(T, angleDeg->at(1));
        OI_Transform_RotateAboutZ(T, angleDeg->at(2));
    }
    if (moveDistance != nullptr)
    {
        T[3][0] = moveDistance->at(0) / 100;
        T[3][1] = moveDistance->at(1) / 100;
        T[3][2] = moveDistance->at(2) / 100;
    }
    oiErrorCode = oiPart->ApplyTransform(T);
    return oiErrorCode == 0;
#endif // !OI_MODE
    return true;
}

void Part::CreateCoordinateSystemByRFPlane(Part part, std::string planeName, std::string csName, Point3D *X, Point3D *Y, Point3D *Z)
{
    std::string assocEntity = part.GetPartName(true);

    std::string ins = "K : $\n";
    ins += "K : $/cr ref cs\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : RFPL\n";
    ins += "K : " + planeName + "\n";
    if (X != nullptr)
    {
        ins += "K : X\n";
        ins += "K : KEY\n";
        ins += "K : " + X->GetStringPoint() + "\n";
        ins += "K : Y\n";
    }
    if (Y != nullptr)
    {
        ins += "K : Y\n";
        ins += "K : KEY\n";
        ins += "K : " + Y->GetStringPoint() + "\n";
        ins += "K : Y\n";
    }
    if (Z != nullptr)
    {
        ins += "K : Z\n";
        ins += "K : KEY\n";
        ins += "K : " + Z->GetStringPoint() + "\n";
        ins += "K : Y\n";
    }
    if (csName != "")
    {
        ins += "K : OP\n";
        ins += "K : N " + csName + "\n";
    }
    ins += "K : OKAY\n";
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

Transform *Part::GetTransformOfCoordinateSystem(Part part, std::string csName)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return false;
    }
    OI_Part_var oiPart = parts[0];
    OI_CoordinateSystem_var cs = oiPart->GetCoordinateSystem(csName.c_str());
    if (CORBA::is_nil(cs))
    {
        return nullptr;
    }
    OI_Transform_var T;
    T = cs->GetTransform(oiErrorCode);
    if (CORBA::is_nil(T))
    {
        return nullptr;
    }
    Transform *transform = new Transform();
    for (int idx = 0; idx < 4; ++idx)
    {
        for (int jdx = 0; jdx < 3; ++jdx)
        {
            if (idx != 3)
            {
                transform->SetData(T[idx][jdx], idx, jdx);
            }
            else
            {
                transform->SetData(1000 * T[idx][jdx], idx, jdx);
            }
        }
    }
    return transform;
#endif // !OI_MODE
    return nullptr;
}

bool Part::CreateCartesianCoordinateSystem(Part part, std::string name, std::array<double, 3> *angleDeg, std::array<double, 3> *moveDistance)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return false;
    }
    OI_Part_var oiPart = parts[0];
    OI_Transform T;
    OI_Transform_SetIdentity(T);
    if (angleDeg != nullptr)
    {
        OI_Transform_RotateAboutX(T, angleDeg->at(0));
        OI_Transform_RotateAboutY(T, angleDeg->at(1));
        OI_Transform_RotateAboutZ(T, angleDeg->at(2));
    }
    if (moveDistance != nullptr)
    {
        T[3][0] = moveDistance->at(0) / 100;
        T[3][1] = moveDistance->at(1) / 100;
        T[3][2] = moveDistance->at(2) / 100;
    }
    oiPart->CreateCoordinateSystem(OI_CoordinateSystemType::E_Cartesian, T, name.c_str());
#endif // !OI_MODE
    return true;
}

void Part::DeleteCoordinateSystem(Part part, std::string name)
{
    std::string assocEntity = part.GetPartName(true);

    std::string ins = "K : $\n";
    ins += "K : $/de\n";
    ins += "K : LAB\n";
    ins += "K : " + assocEntity + "\n";
    ins += "K : CS\n";
    ins += "K : " + name + "\n";
    ins += "K : TRI\n";
    ins += "K : DON\n";
    ins += "K : Y\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

PartInstance::PartInstance(Part part, Assembly *assembly) : partName(part.GetPartName(false)), assemblyName("")
{
    if (assembly != nullptr)
    {
        this->SetAssemblyName(assembly->GetAssemblyName());
    }
}

PartInstance::PartInstance(std::string partName, std::string assemblyName) : partName(partName), assemblyName(assemblyName)
{
}

void PartInstance::SetPartName(std::string partName)
{
    this->partName = partName;
}

std::string PartInstance::GetPartName()
{
    return this->partName;
}

void PartInstance::SetAssemblyName(std::string assemblyName)
{
    this->assemblyName = assemblyName;
}

std::string PartInstance::GetAssemblyName()
{
    return this->assemblyName;
}

std::string PartInstance::GetConcatName()
{
    if (this->assemblyName != "")
    {
        return this->partName + ":" + this->assemblyName;
    }
    return this->partName;
}

int PartInstance::GetLastCurveIndex(bool needProbe)
{
    int lastCurveIndex = 0;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_PartSequence_var parts = oiServer->GetActiveModelFile()->GetParts(this->partName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart = parts[0];
    OI_FeatureModel_var feaModel = oiPart->GetPartModel();
    if (needProbe)
    {
        std::string instructions = "";

        OI_NURBSFactory_var nurbsFactory = oiServer->GetNURBSFactory();
        OI_NURBSFactory::CurveParametersSequence curveParms;
        curveParms.length(1);
        OI_NURBSFactory::LineParameters lineParms;
        lineParms.startPoint = OI_3DPoint{0, 0, 0};
        lineParms.endPoint = OI_3DPoint{1, 1, 1};
        curveParms[0UL].line(lineParms);

        OI_RepairedActionsSequence_var repairActs;
        OI_ErrorLocationSequence_var errorLocSeq;
        OI_CurveSequence_var curves = nurbsFactory->CreateCurves(curveParms, repairActs, errorLocSeq);
        OI_Curve_var probeCurve = curves[0];
        OI_WFCurve_var probeWFCurve = oiPart->CreateWFCurve(nullptr, nullptr, probeCurve);

        lastCurveIndex = probeWFCurve->GetLabel() + 1;

        instructions = "K : $/de\n";
        instructions += "K : LAB\n";
        instructions += "K : " + this->GetAssemblyName() + "\n";
        instructions += "K : C\n";
        instructions += "K : " + Assembly(this->GetAssemblyName()).GetHierarchy(*this) + "\n";
        instructions += "K : C" + std::to_string(probeWFCurve->GetLabel()) + "\n";
        instructions += "K : DON\n";
        instructions += "K : Y\n";
        instructions += "K : $\n";
        PrgFactory::InitPrg();
        PrgFactory::WriteToScript(instructions);
        PrgFactory::ExecutePrg();
    }
    else
    {
        OI_WFCurveSequence_var curves = feaModel->GetAllWFCurves(oiErrorCode);
        for (int idx = 0; idx < curves->length(); ++idx)
        {
            lastCurveIndex = std::max(lastCurveIndex, (int)curves[idx]->GetLabel());
        }
    }
#endif // !OI_MODE
    return lastCurveIndex;
}

void PartInstance::CutInstances(PartInstance cutter, std::vector<std::string> instsToBeCut)
{
    CAX::SwitchDesignMode("Assembly");
    std::string ins = "K : $\n";
    ins += "K : $/co cu\n";
    ins += "K : LAB\n";
    ins += "K : " + cutter.GetAssemblyName() + "\n";
    ins += "K : IN\n";
    ins += "K : " + Assembly(cutter.GetAssemblyName()).GetHierarchy(cutter) + "\n";
    ins += "K : LAB\n";
    for (int idx = 0; idx < instsToBeCut.size(); ++idx)
    {
        ins += "K : " + instsToBeCut[idx] + "\n";
    }
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}