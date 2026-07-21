#include "Constrain.h"
#include "PrgFactory.h"

void Constrain::Parallel(ConstarinPartData constrain)
{
    std::string ins = "K : $\n";
    ins += "K : $/cn pa\n";
    ins += "K : LAB\n";
    ins += "K : " + constrain.part1.GetAssemblyName() + "\n";
    ins += "K : " + constrain.detail1->GetTypeString() + "\n";
    ins += "K : " + constrain.part1.GetPartName() + "\n";
    ins += "K : " + constrain.detail1->GetName() + "\n";
    ins += "K : " + constrain.detail2->GetTypeString() + "\n";
    ins += "K : " + constrain.part2.GetPartName() + "\n";
    ins += "K : " + constrain.detail2->GetName() + "\n";
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void Constrain::CoincidentCollinear(ConstarinPartData constrain)
{
    std::string ins = "K : $\n";
    ins += "K : $/cn cp\n";
    ins += "K : LAB\n";
    ins += "K : " + constrain.part1.GetAssemblyName() + "\n";
    ins += "K : " + constrain.detail1->GetTypeString() + "\n";
    // ins += "K : " + constrain.part1.GetPartName() + "\n";
    ins += "K : " + Assembly(constrain.part1.GetAssemblyName()).GetHierarchy(constrain.part1) + "\n";
    ins += "K : " + constrain.detail1->GetName() + "\n";
    ins += "K : " + constrain.detail2->GetTypeString() + "\n";
    // ins += "K : " + constrain.part2.GetPartName() + "\n";
    ins += "K : " + Assembly(constrain.part2.GetAssemblyName()).GetHierarchy(constrain.part2) + "\n";
    ins += "K : " + constrain.detail2->GetName() + "\n";
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void Constrain::Linear(Assembly assem, ConstarinPartData constrain, Plane dimensionPlane)
{
    std::string ins = "K : $\n";
    ins += "K : $/cn l\n";
    ins += "K : LAB\n";
    ins += "K : " + constrain.part1.GetAssemblyName() + "\n";
    ins += "K : " + constrain.detail1->GetTypeString() + "\n";
    // ins += "K : " + constrain.part1.GetPartName() + "\n";
    ins += "K : " + Assembly(constrain.part1.GetAssemblyName()).GetHierarchy(constrain.part1) + "\n";
    ins += "K : " + constrain.detail1->GetName() + "\n";
    ins += "K : " + constrain.detail2->GetTypeString() + "\n";
    // ins += "K : " + constrain.part2.GetPartName() + "\n";
    ins += "K : " + Assembly(constrain.part2.GetAssemblyName()).GetHierarchy(constrain.part2) + "\n";
    ins += "K : " + constrain.detail2->GetName() + "\n";
    ins += "K : KEY\n";
    ins += "K : POI\n";
    ins += "K : KEY\n";
    ins += "K : " + dimensionPlane.GetNormal().GetStringPoint() + "\n";
    ins += "K : LAB\n";
    ins += "K : \n";
    ins += "K : KEY\n";
    ins += "K : " + dimensionPlane.GetCenter().GetStringPoint() + "\n";
    ins += "K : P\n";
    ins += "K : KEY\n";
    ins += "K : " + dimensionPlane.GetCenter().GetStringPoint() + "\n";
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

std::string Constrain::GetDimensionName(Assembly assembly, int index)
{
    std::string name = "";
    if (index < 0)
    {
        index += 1;
    }
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(assembly.GetAssemblyName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return name;
    }
    OI_DimensionSequence_var dimensions = assem->GetAllDimensions(oiErrorCode);
    if (abs(index) >= dimensions->length())
    {
        return name;
    }
    if (index > 0)
    {
        name = dimensions[index]->GetName(oiErrorCode);
    }
    else
    {
        name = dimensions[dimensions->length() - 1 + index]->GetName(oiErrorCode);
    }
#endif // !OI_MODE
    return name;
}

bool Constrain::ModifyLinear(Assembly assembly, std::string dimensionName, double value)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_AssemblySequence_var assems = oiServer->GetActiveModelFile()->GetAssemblies(assembly.GetAssemblyName().c_str(), "*", "*", -1, oiErrorCode);
    OI_Assembly_var assem;
    if (assems->length() > 0)
    {
        assem = assems[0];
    }
    else
    {
        return false;
    }
    OI_DimensionSequence_var dimensions = assem->GetAllDimensions(oiErrorCode);
    for (int idx = 0; idx < dimensions->length(); ++idx)
    {
        std::string name = dimensions[idx]->GetName(oiErrorCode);
        if (name == dimensionName)
        {
            dimensions[idx]->ModifyValue(value / 1000);
            return true;
        }
    }
#endif // !OI_MODE
    return false;
}

void Constrain::Lock(PartInstance partInst)
{
    std::string ins = "K : $\n";
    ins += "K : $/cn lk\n";
    ins += "K : LAB\n";
    ins += "K : IN\n";
    // ins += "K : " + instanceName + "\n";
    ins += "K : " + Assembly(partInst.GetAssemblyName()).GetHierarchy(partInst) + "\n";
    ins += "K : DON\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}
