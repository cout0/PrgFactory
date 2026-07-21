#pragma once
#include <string>
#include <chrono>
#ifdef OI_MODE
#include <oicinc/OI_Connect.hxx>
#include <oiigen/OI_ErrorCodes.hxx>
#endif // !OI_MODE

#define eps 1e-6
#define inf 1e10
const double PI = 3.14159265358979323846;

class Utils
{
public:
#ifdef OI_MODE
    static OI_Server_var GetOIServer();
#endif // !OI_MODE
    class TimeUsage
    {
    public:
        static void Init();
        static double CalcRunUsageBySecond();
    };
};
