#pragma once
#include "rapidjson/document.h"
#include <string>
#include <utility>
#include <vector>

// 简化版 demo：原工程中 XY/XYs 定义在 Modeling.h（GSSJ 应用层）。
// demo 移除了庞大的 GSSJ 应用层，故将基础设施层用到的坐标类型定义就近放在此头文件。
typedef std::pair<double, double> XY;
typedef std::vector<XY> XYs;

class JsonUtils
{
public:
    // 读取文件内容到字符串
    static std::string ReadJsonToString(const std::string &filename);
    // 读取文件内容到Json对象
    static int ParseJson(const std::string &filename, rapidjson::Document &doc);
    // 拆分逗号分隔的坐标字符串，返回<X,Y>对（支持int/double）
    static XY SplitXY(const std::string &coordStr);
};
