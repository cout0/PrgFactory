// ============================================================================
//  PrgFactory-demo 入口
//  说明：这是 PrgFactory 工程的“简化版演示项目”，只做展示用途。
//  它不依赖任何商用 CAD SDK（不定义 OI_MODE），以“离线落盘”方式运行：
//  把建模过程序列化为 CAX 软件可执行的 K 命令脚本（.prg），输出到 ./output/ 目录。
//
//  运行后程序会：
//    1) 用 DemoBuilder::AutoRun() 走完一遍装配骨架（建造者+模板方法+策略+组合+命令+门面）；
//    2) 把生成的多个 demo*.prg 合并为单个 ./output/demo_all.prg 方便查看；
//    3) 在控制台打印合并后的 K 命令脚本内容。
// ============================================================================
#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>
#include "DemoBuilder.h"

namespace fs = std::filesystem;

// 把 ./output/demo*.prg 按文件名排序后合并为单个脚本，返回合并内容
static std::string MergeGeneratedScripts(const std::string &outputDir,
                                         const std::string &mergedPath)
{
    if (!fs::exists(outputDir))
    {
        return "";
    }

    // 收集 demo*.prg（排除合并产物 demo_all.prg）
    std::vector<fs::path> files;
    for (const auto &entry : fs::directory_iterator(outputDir))
    {
        if (!entry.is_regular_file())
        {
            continue;
        }
        std::string name = entry.path().filename().string();
        if (name.rfind("demo", 0) == 0 && name.find("_all") == std::string::npos
            && entry.path().extension() == ".prg")
        {
            files.push_back(entry.path());
        }
    }
    // 按文件名中的数字排序，保证命令时序（demo0 < demo1 < demo2 ... < demo10）
    auto fileIndex = [](const fs::path &p) -> long
    {
        std::string name = p.filename().string();
        std::string num;
        for (char c : name)
        {
            if (std::isdigit((unsigned char)c))
            {
                num += c;
            }
            else if (!num.empty())
            {
                break;
            }
        }
        return num.empty() ? 0L : std::stol(num);
    };
    std::sort(files.begin(), files.end(),
              [&](const fs::path &a, const fs::path &b)
              { return fileIndex(a) < fileIndex(b); });

    std::string merged;
    for (const auto &f : files)
    {
        std::ifstream in(f, std::ios::binary);
        std::string content((std::istreambuf_iterator<char>(in)),
                            std::istreambuf_iterator<char>());
        merged += "# ===== " + f.filename().string() + " =====\n";
        merged += content;
        if (!content.empty() && content.back() != '\n')
        {
            merged += "\n";
        }
    }

    std::ofstream out(mergedPath, std::ios::binary | std::ios::trunc);
    out << merged;
    return merged;
}

int main()
{
    std::cout << "============================================================" << std::endl;
    std::cout << "  PrgFactory-demo  (简化版演示项目，仅作展示用途)" << std::endl;
    std::cout << "  说明：离线模式运行，不依赖商用 CAD SDK，" << std::endl;
    std::cout << "        只把建模过程生成为 K 命令脚本 (.prg) 落盘到 ./output/" << std::endl;
    std::cout << "============================================================" << std::endl
              << std::endl;

    // 1) 运行演示装配流程
    DemoBuilder builder(Assembly("DemoAssembly", "Main"), "data.json");
    builder.AutoRun();

    std::cout << std::endl
              << "------------------------------------------------------------" << std::endl;
    std::cout << "合并生成的 K 命令脚本 ..." << std::endl;

    // 2) 合并 demo*.prg 为 demo_all.prg
    std::string outputDir = "./output";
    std::string mergedPath = outputDir + "/demo_all.prg";
    std::string merged = MergeGeneratedScripts(outputDir, mergedPath);

    // 3) 打印合并后内容
    std::cout << std::endl
              << "===== 生成的 K 命令脚本合并内容 (" << mergedPath << ") =====" << std::endl;
    std::cout << merged << std::endl;
    std::cout << "===== 脚本结束 =====" << std::endl;

    std::cout << std::endl
              << "提示：可打开 " << mergedPath << " 查看完整 K 命令脚本。" << std::endl;
    std::cout << "      在线模式(定义 OI_MODE 编译)下，这些脚本会被发送到 CAX 内核真实执行。" << std::endl;
    return 0;
}
