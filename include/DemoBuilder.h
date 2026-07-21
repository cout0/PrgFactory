#pragma once
#include "Utils.h"
#include "Point3D.h"
#include "Part.h"
#include "Assembly.h"
#include "Constrain.h"
#include "CAX.h"
#include "Pattern.h"
#include "Circle.h"
#include "ExtrudeParms.h"
#include "JsonUtils.h"
#include "rapidjson/document.h"
#include <string>
#include <vector>

// ============================================================================
//  DemoBuilder —— 简化版应用层
//  对应原工程中 GSSJ（管壳式换热器装配构建器）的角色，但只保留最小可演示逻辑。
//
//  本类集中演示原工程的 7 个 GoF 设计模式中的 5 个：
//    1) 建造者模式 Builder      —— AutoRun 是 Director（步骤骨架），
//                                   InstallOneXXX / DrillXXX 是 ConcreteBuilder（每步建造方法）。
//    2) 模板方法 Template Method —— AutoRun() 固定 “初始化→装底座→钻孔→阵列→装圆柱→约束→收尾”
//                                   的步骤顺序，子步骤可被替换（钩子）。
//    3) 策略模式 Strategy        —— 钻孔用 Circle（线框策略），阵列用 RectPatternParms /
//                                   CirclePatternParms（阵列策略），客户端持基类指针。
//    4) 组合模式 Composite       —— Assembly + Part + PartInstance 构成装配树。
//    5) 命令模式 Command         —— 每个建造步骤通过门面把 “K : ...” 字符串写入 .prg 脚本队列。
//  另两个模式（门面 Facade / 适配器 Adapter）体现在被调用的 CAX、PrgFactory、Constrain 中：
//    - Facade：CAX/PrgFactory/Constrain 屏蔽底层细节，对外只给语义化接口；
//    - Adapter：门面内部用 #ifdef OI_MODE 在 “OI CORBA 在线执行” 与 “本地 .prg 落盘” 之间二选一，
//      同一套接口签名在两种环境下均可编译链接（demo 默认离线落盘）。
// ============================================================================

class DemoBuilder
{
private:
    // -------- 组合模式：装配树根节点 --------
    Assembly assembly;

    // -------- 基础设施层：JSON 配置（换热器布管参数） --------
    rapidjson::Document doc;
    std::string jsonFile;

    // 从 JSON 读取并缓存的关键参数（演示数据驱动建模）
    double shellInnerRadius = 0.0;   // 壳程内半径
    double tubeOuterRadius = 0.0;    // 换热管外半径
    std::vector<std::pair<double, double>> tubeCenters; // 取自 data.json 的管心坐标

    // 装配树中的关键零件（叶子节点），供后续步骤引用
    Part basePlate;
    Part cylinder;

    // 读取 JSON 配置（基础设施层 JsonUtils + RapidJSON）
    bool LoadConfig(const std::string &filename);

    // -------- ConcreteBuilder 步骤：每步封装一段 K 命令序列 --------
    void InitEnvironment();                       // 切换建模模式 + 清理视图
    void InstallOneBasePlate();                   // 装底座（壳程筒体简化）
    void DrillOneHole(Point3D center, double r);  // 画圆线框 + 拉伸切除（策略 + 命令）
    void PatternHolesByRect();                    // 矩形阵列（策略 + 模板方法）
    void PatternHolesByCircle();                  // 圆形阵列（策略 + 模板方法）
    void InstallOneCylinder();                    // 装一根换热管（组合 + 门面）
    void ConstrainCylinderToBase();               // 同轴约束（PartDetail 继承体系 + 门面）

public:
    DemoBuilder(Assembly assembly = Assembly("DemoAssembly", "Main"),
                std::string jsonFile = "data.json");

    // -------- 模板方法：装配骨架（固定步骤顺序） --------
    void AutoRun();
};
