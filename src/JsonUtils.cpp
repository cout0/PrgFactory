#include "JsonUtils.h"
#include "rapidjson/error/en.h"
#include <iostream>
#include <fstream>

std::string JsonUtils::ReadJsonToString(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "无法打开文件: " << filename << std::endl;
        return "";
    }

    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();
    return content;
}

int JsonUtils::ParseJson(const std::string &filename, rapidjson::Document &doc)
{
    std::string jsonContent = ReadJsonToString(filename);
    if (jsonContent.empty())
    {
        return -1;
    }

    // 解析JSON（和字符串解析逻辑一致）
    rapidjson::ParseResult parseResult = doc.Parse(jsonContent.c_str());

    if (!parseResult)
    {
        std::cerr << "JSON解析失败: " << GetParseError_En(parseResult.Code())
                  << " (偏移量: " << parseResult.Offset() << ")" << std::endl;
        return -1;
    }

    return 0;
}

XY JsonUtils::SplitXY(const std::string &coordStr)
{
    // 1. 查找逗号位置
    size_t commaPos = coordStr.find(',');
    if (commaPos == std::string::npos)
    {
        throw std::invalid_argument("坐标字符串无逗号分隔符: " + coordStr);
    }

    // 2. 分割X和Y字符串
    std::string xStr = coordStr.substr(0, commaPos);
    std::string yStr = coordStr.substr(commaPos + 1);

    // 3. 去除字符串前后空格（可选，处理"  100 ,  200  "这类情况）
    auto trim = [](std::string s)
    {
        s.erase(0, s.find_first_not_of(" \t"));
        s.erase(s.find_last_not_of(" \t") + 1);
        return s;
    };
    xStr = trim(xStr);
    yStr = trim(yStr);

    // 4. 转换为数值（double兼容int和小数）
    try
    {
        double x = stod(xStr);
        double y = stod(yStr);
        return XY({x, y});
    }
    catch (const std::exception &e)
    {
        throw std::invalid_argument("坐标转换失败: " + coordStr + "，错误: " + e.what());
    }
}
