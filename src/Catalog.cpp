#include "Catalog.h"
#include "Utils.h"
#ifdef OI_MODE
#include <oicinc/OI_Connect.hxx>
#include <oiigen/OI_ErrorCodes.hxx>
#include <oiigen/OI_StandardFeature.hxx>
#include <oiigen/OI_AnalyticSurface.hxx>
#endif // !OI_MODE

bool Catalog::CopyPartToMainBin(std::string partName, std::string catalogName, std::map<std::string, double> *style, std::string newName)
{
#ifdef OI_MODE
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_ErrorCode oiErrorCode = 0;
    OI_CatalogSequence_var catalogs = oiServer->GetDefaultProject()->GetCatalogs(catalogName.c_str(), oiErrorCode);
    if (catalogs->length() < 1)
    {
        return false;
    }
    OI_Catalog_var catalog = catalogs[0];
    OI_PartSequence_var parts = catalog->GetParts(partName.c_str(), "*", "*", -1, oiErrorCode);
    if (parts->length() < 1)
    {
        return false;
    }
    OI_Part_var part = parts[0];
    if (style != nullptr)
    {
        OI_StyleTable_var sTB = catalog->GetPartStyleTable(part);
        OI_StyleSequence_var oiStyleSeq = sTB->GetStyles(oiErrorCode);
        if (oiStyleSeq->length() < 1)
        {
            return false;
        }
        OI_Style_var oiStyle = oiStyleSeq[0];
        if (style != nullptr)
        {
            OI_ParameterValueSequence_var values = oiStyle->GetParameterValues(oiErrorCode);
            for (int idx = 0; idx < values->length(); ++idx)
            {
                OI_ParameterValue_var value = values[idx];
                std::string key = value->GetName(oiErrorCode);
                if (style->find(key) == style->end())
                {
                    continue;
                }
                value->SetValue(style->at(key) / 1000);
            }
        }
        OI_Part_var newPart = catalog->CopyPart(part, oiStyle);
        if (newName.size())
        {
            return newPart->Rename(newName.c_str()) == 0;
        }
        return true;
    }
    else
    {
        // 似乎不可以走到这个分支，空指针copy失败
        OI_Part_var newPart = catalog->CopyPart(part, nullptr);
        if (newName.size())
        {
            newPart->Rename(newName.c_str());
        }
        return true;
    }
#endif // !OI_MODE
    return false;
}