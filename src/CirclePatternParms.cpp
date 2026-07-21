#include "Pattern.h"
#include "PrgFactory.h"

CirclePatternParms::CirclePatternParms(
    int N,
    Point3D center,
    double totalAngle,
    bool isTargetCenter,
    int featureLabel, std::string patternRefSurface,
    std::vector<std::string> supressRange) : N(N),
                                             center(center),
                                             totalAngle(totalAngle),
                                             isTargetCenter(isTargetCenter),
                                             featureLabel(featureLabel),
                                             patternRefSurface(patternRefSurface),
                                             supressRange(supressRange)
{
}

std::string CirclePatternParms::GenerateInstruction(Part part)
{
    std::string instructions = "K : $\n";

    instructions += "K : $/co ci\n";
    instructions += "K : LAB\n";
    instructions += "K : " + part.GetPartName(true) + "\n";
    instructions += "K : FEA\n";
    if (this->featureLabel == 0)
    {
        FeatureData *fData = new FeatureData();
        this->featureLabel = part.GetFeatureLabel("R", fData);
        this->patternRefSurface = Part::GetParallelSurfaceName(part, *fData->GetDirection());
    }
    instructions += "K : " + std::to_string(this->featureLabel) + "\n";
    instructions += "K : DON\n";
    instructions += "K : LAB\n";
    instructions += "K : " + part.GetPartName(true) + "\n";
    // instructions += "K : S\n";
    instructions += "K : RFPL\n";
    // instructions += "K : \n";
    instructions += "K : " + this->patternRefSurface + "\n";
    instructions += "K : KEY\n";
    instructions += "K : " + center.GetStringPoint() + "\n";
    instructions += "K : LAB\n";
    instructions += "K : " + part.GetPartName(true) + "\n";
    instructions += "K : \n";
    if (isTargetCenter)
    {
        instructions += "K : O T\n";
    }
    else
    {
        instructions += "K : O R\n";
    }
    instructions += "K : N " + std::to_string(this->N) + "\n";
    instructions += "K : T " + std::to_string(this->totalAngle) + "\n";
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
