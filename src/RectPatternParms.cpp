#include "Pattern.h"
#include "PrgFactory.h"

RectPatternParms::RectPatternParms(
    int NX, double DX, int NY, double DY,
    int featureLabel, std::string patternRefSurface,
    std::vector<std::string> supressRange) : NX(NX), DX(DX), NY(NY), DY(DY),
                                             featureLabel(featureLabel),
                                             patternRefSurface(patternRefSurface),
                                             supressRange(supressRange)
{
}

std::string RectPatternParms::GenerateInstruction(Part part)
{
    std::string instructions = "K : $\n";

    instructions += "K : $/co re\n";
    instructions += "K : LAB\n";
    instructions += "K : " + part.GetPartName(true) + "\n";
    instructions += "K : FEA\n";
    if (this->featureLabel == 0)
    {
        FeatureData *fData = new FeatureData();
        this->featureLabel = part.GetFeatureLabel("R", fData);
        // this->patternSurface = Part::GetParallelSurfaceName(part, *fData->GetDirection());
    }
    instructions += "K : " + std::to_string(this->featureLabel) + "\n";
    instructions += "K : DON\n";
    instructions += "K : LAB\n";
    instructions += "K : " + part.GetPartName(true) + "\n";
    // instructions += "K : S\n";
    instructions += "K : RFPL\n";
    // instructions += "K : \n";
    instructions += "K : " + this->patternRefSurface + "\n";
    instructions += "K : NX " + std::to_string(this->NX) + "\n";
    instructions += "K : DX " + std::to_string(this->DX) + "\n";
    instructions += "K : NY " + std::to_string(this->NY) + "\n";
    instructions += "K : DY " + std::to_string(this->DY) + "\n";
    if (!this->supressRange.empty())
    {
        instructions += "K : S,A\n";
        for (int idx = 0; idx < supressRange.size(); ++idx)
        {
            instructions += "K : " + this->supressRange[idx] + "\n";
        }
        instructions += "K : \n";
        instructions += "K : DON\n";
    }
    instructions += "K : OKAY\n";
    return instructions;
}
