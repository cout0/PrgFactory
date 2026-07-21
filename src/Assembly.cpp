#include "Assembly.h"
#include "CAX.h"
#include "Utils.h"
#include "PrgFactory.h"
#include <stack>
#ifdef OI_MODE
#include <oiigen/OI_Command.hxx>
#include <oicinc/OI_CommandWait.hxx>
#include <oicinc/OI_ErrorCodes.h>
#include <oiigen/OI_AssemInst.hxx>
#include <oiigen/OI_PartInst.hxx>
#include <oicinc/OI_Trnsfrm.hxx>
#endif // !OI_MODE

Assembly::Assembly(std::string assemblyName, std::string binName) : assemblyName(assemblyName), binName(binName)
{
}

void Assembly::SetAssemblyName(std::string assemblyName)
{
    this->assemblyName = assemblyName;
}

std::string Assembly::GetAssemblyName()
{
    return this->assemblyName;
}

void Assembly::SetBinName(std::string binName)
{
    this->binName = binName;
}

std::string Assembly::GetBinName()
{
    return this->binName;
}

std::string Assembly::GetConCatName()
{
    if (this->binName != "")
    {
        return this->assemblyName + ":;," + this->binName;
    }
    return this->assemblyName;
}

std::string Assembly::GetHierarchy(Assembly assembly)
{
    int count = 0;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(this->assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return false;
    }

    OI_Instance_var inst = assem->GetRootInstance();
    std::stack<OI_Instance_var> stk;
    stk.push(inst);

    while (!stk.empty())
    {
        count++;
        inst = stk.top();
        stk.pop();
        if (inst->GetObjectType() == OI_Root::ObjectType::E_PartInstance)
        {
            continue;
        }
        std::string assemName = OI_AssemblyInstance::_narrow(inst)->GetAssembly()->GetName(oiErrorCode);
        if (assemName == assembly.GetAssemblyName())
        {
            // std::cout << "Hi" + std::to_string(count) << std::endl;
            return "Hi" + std::to_string(count);
        }
        OI_InstanceSequence_var instSeq = OI_AssemblyInstance::_narrow(inst)->GetChildren(oiErrorCode);
        for (int idx = instSeq->length() - 1; idx >= 0; --idx)
        {
            stk.push(instSeq[idx]);
        }
    }
#endif // !OI_MODE
    return "";
}

std::string Assembly::GetHierarchy(PartInstance partInst)
{
    int count = 0;
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(this->assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return false;
    }

    OI_Instance_var inst = assem->GetRootInstance();
    std::stack<OI_Instance_var> stk;
    stk.push(inst);

    while (!stk.empty())
    {
        count++;
        inst = stk.top();
        stk.pop();
        if (inst->GetObjectType() == OI_Root::ObjectType::E_PartInstance)
        {
            std::string partName = OI_PartInstance::_narrow(inst)->GetName(oiErrorCode);
            // partName = partName.substr(0, partName.find_last_of('_'));
            std::string assemName = OI_AssemblyInstance::_narrow(inst->GetParent())->GetAssembly()->GetName(oiErrorCode);
            if (partName == partInst.GetPartName())
            {
                if (assemName == partInst.GetAssemblyName() || partInst.GetAssemblyName() == "*")
                {
                    // std::cout << "Hi" + std::to_string(count) << std::endl;
                    return "Hi" + std::to_string(count);
                }
                else
                {
                    continue;
                }
            }
            else
            {
                continue;
            }
        }

        OI_InstanceSequence_var instSeq = OI_AssemblyInstance::_narrow(inst)->GetChildren(oiErrorCode);
        for (int idx = instSeq->length() - 1; idx >= 0; --idx)
        {
            stk.push(instSeq[idx]);
        }
    }
#endif // !OI_MODE
    return "";
}

bool Assembly::MoveTo(Assembly assembly, std::string newParent, std::string partPreFix)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(this->assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var oiAssembly;
    if (assems->length() > 0)
    {
        oiAssembly = assems[0];
    }
    else
    {
        return false;
    }
    // OpenPLM::AssemblyImplementation *subAssembly = dynamic_cast<OpenPLM::AssemblyImplementation *>(newParent);
    OI_AssemblyInstance_var oiAssemblyInstance = OI_AssemblyInstance::_narrow(oiAssembly->GetRootInstance());
    OI_AssemblyInstance_var subAssemblyInstance = nullptr;
    OI_InstanceSequence_var oiInstanceSequence = oiAssemblyInstance->GetChildren(oiErrorCode);
    OI_InstanceSequence parts;
    int partsLen = 0;
    parts.length(100);
    for (int idx = 0; idx < oiInstanceSequence->length(); idx++)
    {
        std::string name;
        if (oiInstanceSequence[idx]->GetObjectType() == OI_Root::ObjectType::E_PartInstance)
        {
            name = OI_PartInstance::_narrow(oiInstanceSequence[idx])->GetPart()->GetName(oiErrorCode);
            if (name.substr(0, partPreFix.size()) == partPreFix)
            {
                parts[partsLen++] = oiInstanceSequence[idx];
            }
        }
        else if (oiInstanceSequence[idx]->GetObjectType() == OI_Root::ObjectType::E_AssemblyInstance)
        {
            name = OI_AssemblyInstance::_narrow(oiInstanceSequence[idx])->GetAssembly()->GetName(oiErrorCode);
            if (name.substr(0, partPreFix.size()) == newParent)
            {
                subAssemblyInstance = OI_AssemblyInstance::_narrow(oiInstanceSequence[idx]);
            }
        }
    }
    if (CORBA::is_nil(subAssemblyInstance) == true)
    {
        throw std::runtime_error("MoveTo");
    }
    for (int idx = 0; idx < partsLen; ++idx)
    {
        subAssemblyInstance->CreateChildInstanceByCopy(parts[idx]);
    }
    for (int idx = 0; idx < partsLen; ++idx)
    {
        oiAssemblyInstance->DeleteChildInstance(parts[idx]);
    }
#endif // !OI_MODE
}

void Assembly::SetSupress(std::string assemNode, bool supress)
{
    this->SetSupress((std::vector<std::string>{assemNode}), supress);
}

void Assembly::SetSupress(std::vector<std::string> assemNodes, bool supress)
{
    CAX::SwitchDesignMode("Assembly");
    std::string ins = "K : $\n";
    if (supress)
    {
        ins += "K : $/at su\n";
    }
    else
    {
        ins += "K : $/at un\n";
    }
    ins += "K : LAB\n";
    ins += "K : IN\n";
    for (int idx = 0; idx < assemNodes.size(); ++idx)
    {
        ins += "K : " + assemNodes[idx] + "\n";
    }
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg();
}

bool Assembly::CreateAssembly(Assembly assembly)
{
    if (assembly.binName == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(assembly.binName.c_str(), oiErrorCode);
    OI_Bin_var bin = bins[0];
    bin->CreateAssembly(assembly.assemblyName.c_str(), "");
    return oiServer->GetErrorCode() == 0;
#endif // !OI_MODE
    return false;
}

bool Assembly::AddAssembly(Assembly parentAssembly, Assembly childAssembly)
{
    if (parentAssembly.binName == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(parentAssembly.binName.c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_AssemblySequence_var assems = pBin->GetAssemblies(parentAssembly.assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var pAssem;
    if (assems->length() > 0)
    {
        pAssem = assems[0];
    }
    else
    {
        pAssem = pBin->CreateAssembly(parentAssembly.assemblyName.c_str(), "");
        if (oiServer->GetErrorCode() != 0)
        {
            return false;
        }
    }

    bins = oiServer->GetActiveModelFile()->GetBins(childAssembly.binName.c_str(), oiErrorCode);
    OI_Bin_var cBin = bins[0];
    assems = cBin->GetAssemblies(childAssembly.assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var cAssem;
    if (assems->length() > 0)
    {
        cAssem = assems[0];
    }
    else
    {
        cAssem = cBin->CreateAssembly(childAssembly.assemblyName.c_str(), "");
        if (oiServer->GetErrorCode() != 0)
        {
            return false;
        }
    }

    OI_AssemblyInstance_var assemInst = OI_AssemblyInstance::_narrow(pAssem->GetRootInstance());
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var originAssem = wServer->GetAssembly();
    if (!wServer->IsOnWorkbench(pAssem))
    {
        wServer->GetOnto(pAssem);
    }
    assemInst->CreateChildInstance(cAssem);
    if (!CORBA::is_nil(originAssem))
    {
        wServer->GetOnto(originAssem);
    }
    return oiServer->GetErrorCode() == 0;
#endif // !OI_MODE
    return false;
}

PartInstance *Assembly::AddPart(Assembly assembly, Part part, std::string instanceName)
{
    if (assembly.binName == "")
    {
        return nullptr;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(assembly.binName.c_str(), oiErrorCode);
    OI_Bin_var bin = bins[0];
    OI_AssemblySequence_var assems = bin->GetAssemblies(assembly.assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        assem = bin->CreateAssembly(assembly.assemblyName.c_str(), "");
        if (oiServer->GetErrorCode() != 0)
        {
            return nullptr;
        }
    }

    bins = oiServer->GetActiveModelFile()->GetBins(part.GetBinName().c_str(), oiErrorCode);
    OI_Bin_var pBin = bins[0];
    OI_PartSequence_var parts = pBin->GetParts(part.GetPartName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Part_var oiPart;
    if (parts->length() > 0)
    {
        oiPart = parts[0];
    }
    else
    {
        return nullptr;
    }

    OI_AssemblyInstance_var assemInst = OI_AssemblyInstance::_narrow(assem->GetRootInstance());
    OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
    OI_Assembly_var originAssem = wServer->GetAssembly();
    if (!wServer->IsOnWorkbench(assem))
    {
        wServer->GetOnto(assem);
    }

    OI_Instance_var newPart = assemInst->CreateChildInstance(oiPart);
    if (instanceName != "")
    {
        newPart->SetName(instanceName.c_str());
    }
    else
    {
        newPart->SetName(part.GetPartName().c_str());
    }

    if (!CORBA::is_nil(originAssem))
    {
        wServer->GetOnto(originAssem);
    }
    if (oiServer->GetErrorCode() != 0)
    {
        return nullptr;
    }
    return new PartInstance(Part(newPart->GetName(oiErrorCode)), &assembly);
#endif // !OI_MODE
    return nullptr;
}

bool Assembly::DeleteAssembly(Assembly assembly)
{
    if (assembly.binName == "")
    {
        return false;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_BinSequence_var bins = oiServer->GetActiveModelFile()->GetBins(assembly.binName.c_str(), oiErrorCode);
    OI_Bin_var bin = bins[0];
    OI_AssemblySequence_var assems = bin->GetAssemblies(assembly.assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return false;
    }
    bin->DeleteAssembly(assem);
    if (oiServer->GetErrorCode() != 0)
    {
        return false;
    }
#endif // !OI_MODE
    return false;
}

bool Assembly::ApplyTransform(Assembly assembly, std::string instanceName, Point3D *angleDeg, Point3D *moveDistance)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(assembly.assemblyName.c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return false;
    }

    OI_AssemblyInstance_var assemInst = OI_AssemblyInstance::_narrow(assem->GetRootInstance());
    OI_InstanceSequence_var instSeq = assemInst->GetChildren(oiErrorCode);

    for (int idx = 0; idx < instSeq->length(); ++idx)
    {
        std::string itemName = instSeq[idx]->GetName(oiErrorCode);
        if (itemName.size() < instanceName.size())
            continue;
        if (itemName.substr(0, instanceName.size()) != instanceName)
            continue;

        OI_Transform T;
        OI_Transform_SetIdentity(T);
        if (angleDeg != nullptr)
        {
            OI_Transform_RotateAboutX(T, angleDeg->GetX());
            OI_Transform_RotateAboutY(T, angleDeg->GetY());
            OI_Transform_RotateAboutZ(T, angleDeg->GetZ());
        }
        if (moveDistance != nullptr)
        {
            T[3][0] = moveDistance->GetX() / 1000;
            T[3][1] = moveDistance->GetY() / 1000;
            T[3][2] = moveDistance->GetZ() / 1000;
        }
        OI_WorkbenchServer_var wServer = oiServer->GetWorkbenchServer();
        OI_Assembly_var originAssem = wServer->GetAssembly();
        if (!wServer->IsOnWorkbench(assem))
        {
            wServer->GetOnto(assem);
        }
        oiErrorCode = instSeq[idx]->ApplyTransform(T);
        if (!CORBA::is_nil(originAssem))
        {
            wServer->GetOnto(originAssem);
        }
        return oiErrorCode == 0;
    }

#endif // !OI_MODE
    return false;
}
