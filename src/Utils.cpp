#include "Utils.h"
#include <iostream>
#include <algorithm>

#ifdef OI_MODE
#include <oicinc/OI_Connect.hxx>
#include <oicinc/OI_ErrorCodes.h>
#endif // !OI_MODE

#ifdef OI_MODE
OI_Server_var Utils::GetOIServer()
{
    int argc = 1;
    static char argv0[255] = {"MyProgram"};
    static char argv1[255] = {NULL};
    static char *argv[2] = {argv0, argv1};
    static OI_Server_var oiServer = OI_Connect(argc, argv);
    if (CORBA::is_nil(oiServer))
    {
        std::cerr << "Error: oiServer is null" << std::endl;
    }
    else
    {
        std::cout << "Ready" << std::endl;
    }
    return oiServer;
}
#endif // !OI_MODE

static std::chrono::high_resolution_clock::time_point start;

void Utils::TimeUsage::Init()
{
     start = std::chrono::high_resolution_clock::now();
}

double Utils::TimeUsage::CalcRunUsageBySecond()
{
    std::chrono::high_resolution_clock::time_point end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
}