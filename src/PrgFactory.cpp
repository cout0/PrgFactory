#include <fstream>
#include <chrono>
#include <thread>
#include "PrgFactory.h"
#ifdef OI_MODE
#include <oiigen/OI_Command.hxx>
#include <oicinc/OI_CommandWait.hxx>
#include <oiigen/OI_ErrorCodes.hxx>
#endif // !OI_MODE

// 简化版 demo：脚本输出到工程根目录下的 ./output/ 目录，便于查看生成的 K 命令。
// 原工程默认输出到 C:\tmp\tmp*.prg（依赖固定临时目录），demo 改为相对路径。
const static std::string defaultPrg = "./output/demo";
static int fileCount = -1;

std::ofstream PrgFactory::outFile;

std::string PrgFactory::GetPrgPath(std::string prgPath)
{
    if (prgPath == "")
    {
        prgPath = defaultPrg + std::to_string(fileCount) + ".prg";
    }

    std::filesystem::path absPath = std::filesystem::absolute(prgPath);

    // 标准化路径（去除多余的 . 和 ..，统一路径分隔符）
    absPath = absPath.lexically_normal();

    std::string path = absPath.string();

    return path;
}

void PrgFactory::InitPrg(std::string path)
{
    fileCount = (fileCount + 1) % 20;
    path = PrgFactory::GetPrgPath(path);

    std::filesystem::path dirPath = std::filesystem::path(path).parent_path();
    // 简化版 demo：自动创建输出目录，保证首次运行即可在 ./output/ 看到生成的脚本
    if (!dirPath.empty())
    {
        std::filesystem::create_directories(dirPath);
    }

    PrgFactory::outFile = std::ofstream(path, std::ios::out | std::ios::trunc);
    if (!PrgFactory::outFile)
    {
        std::cout << "无法打开文件：" << path << std::endl;
    }

    std::cout << "开始写文件：" << path << std::endl;
}

void PrgFactory::WriteToScript(std::string cmdStr)
{
    PrgFactory::outFile << cmdStr;
}

void PrgFactory::ExecutePrg(std::string path, bool wait)
{
    path = PrgFactory::GetPrgPath(path);
    PrgFactory::outFile.close();
#ifdef OI_MODE
    std::string cmdString = "/F PR R FIL " + path + " OKAY";
    OI_Server_var oiServer = Utils::GetOIServer();
    OI_CommandServer_var cmdServer = oiServer->GetCommandServer();
    OI_ErrorCode oiErrorCode = 0;

    if (!wait)
    {
        cmdServer->SendCommand(cmdString.c_str());
        std::this_thread::sleep_for(std::chrono::seconds(1));
        return;
    }

    OI_CommandWait cmdWait(cmdServer);
    oiErrorCode = cmdWait.SendCommand(cmdString.c_str(), OI_CommandWait::E_Neither);
    if (oiErrorCode == 0)
    {
        return;
    }

    std::cout << "Send command failed!\n";
    long *piErrors;
    int iNumErrors = cmdWait.GetErrors(piErrors);
    for (int idx = 0; idx < iNumErrors; ++idx)
    {
        std::string errorMessage = oiServer->GetErrorMessage(piErrors[idx]);
    }
#endif // !OI_MODE
}
