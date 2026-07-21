#include "Pattern.h"
#include "PrgFactory.h"

void Pattern::PatternOnPart(Part part, PatternParms *pParms)
{
    if (pParms == nullptr)
    {
        return;
    }
    std::string ins = pParms->GenerateInstruction(part);

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

void Pattern::PatternOnAssembly(std::string instanceName, PartInstance partInst, std::string featureName)
{
    std::string ins = "K : $\n";
    ins += "K : $/co map\n";
    ins += "K : CR\n";
    ins += "K : LAB\n";
    ins += "K : IN\n";
    ins += "K : " + instanceName + "\n";
    ins += "K : DON\n";
    ins += "K : LAB\n";
    ins += "K : " + partInst.GetAssemblyName() + "\n";
    ins += "K : " + Assembly(partInst.GetAssemblyName()).GetHierarchy(partInst) + "\n";
    ins += "K : " + featureName + "\n";
    ins += "K : CANC\n";
    ins += "K : $\n";

    PrgFactory::InitPrg();
    PrgFactory::WriteToScript(ins);
    PrgFactory::ExecutePrg("", false);
}

PatternParms::PatternParms()
{
}
