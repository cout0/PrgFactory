#include "DemoBuilder.h"
#include "PartDetail.h"
#include <iostream>
#include <cmath>

DemoBuilder::DemoBuilder(Assembly assembly, std::string jsonFile)
    : assembly(assembly), jsonFile(jsonFile),
      basePlate("BasePlate"), cylinder("Tube_001")
{
}

// ============================================================================
// 基础设施层：读取 JSON 配置
// 演示 RapidJSON 解析 + JsonUtils::SplitXY 工具方法。
// 原工程中 GSSJ 读取完整的换热器布管 JSON（折流板、拉杆、滑道等），demo 只取壳内半径、
// 管外半径与前若干根管心坐标，足以展示“数据驱动生成 K 命令”的思路。
// ============================================================================
bool DemoBuilder::LoadConfig(const std::string &filename)
{
    if (JsonUtils::ParseJson(filename, doc) != 0)
    {
        std::cerr << "[DemoBuilder] 读取 JSON 失败: " << filename << std::endl;
        return false;
    }

    if (doc.HasMember("shellInnerRadius") && doc["shellInnerRadius"].IsDouble())
    {
        shellInnerRadius = doc["shellInnerRadius"].GetDouble();
    }
    if (doc.HasMember("tubeOuterRadius") && doc["tubeOuterRadius"].IsDouble())
    {
        tubeOuterRadius = doc["tubeOuterRadius"].GetDouble();
    }

    // 取前若干根换热管的管心坐标（演示数据驱动循环）
    if (doc.HasMember("tubes") && doc["tubes"].IsArray())
    {
        const int sampleCount = 3; // demo 只取 3 根，避免输出过长
        const auto &tubes = doc["tubes"];
        for (rapidjson::SizeType i = 0; i < tubes.Size() && (int)i < sampleCount; ++i)
        {
            if (tubes[i].IsObject() && tubes[i].HasMember("center") && tubes[i]["center"].IsString())
            {
                // 策略：JsonUtils::SplitXY 把 "x,y" 字符串拆成数值对
                XY xy = JsonUtils::SplitXY(tubes[i]["center"].GetString());
                tubeCenters.push_back(xy);
            }
        }
    }

    std::cout << "[DemoBuilder] 配置加载完成: 壳内半径=" << shellInnerRadius
              << ", 管外半径=" << tubeOuterRadius
              << ", 采样管心数=" << tubeCenters.size() << std::endl;
    return true;
}

// ============================================================================
// ConcreteBuilder 步骤 1：初始化环境
// 门面模式：CAX::SwitchDesignMode / CAX::CleanView 屏蔽底层 K 命令拼接细节。
// ============================================================================
void DemoBuilder::InitEnvironment()
{
    std::cout << "[DemoBuilder] 步骤1: 初始化建模环境" << std::endl;
    CAX::SwitchDesignMode("Modeler");
    CAX::CleanView();
}

// ============================================================================
// ConcreteBuilder 步骤 2：装配底座（壳程筒体简化为一块底板）
// 组合模式：Assembly::AddPart 把叶子零件挂到装配树根节点。
// 门面模式：CAX::PutAway / CAX::GetOnto 把零件“收起/上工作台”。
//   注：离线模式下 PutAway/GetOnto 不产生 K 命令（它们是 OI 服务器侧操作），
//       仅演示调用链；在线模式(OI_MODE)下才会真正驱动 CAD 内核。
// ============================================================================
void DemoBuilder::InstallOneBasePlate()
{
    std::cout << "[DemoBuilder] 步骤2: 装配底座 " << basePlate.GetPartName() << std::endl;
    Assembly::AddPart(assembly, basePlate, "BasePlate_Inst");
    CAX::PutAway(basePlate);
    CAX::GetOnto(basePlate);
}

// ============================================================================
// ConcreteBuilder 步骤 3：钻一个孔
// 策略模式：Circle 是 Wireframe 线框策略的具体子类，GenerateInstruction() 生成画圆 K 命令。
// 命令模式：CAX::DrawWireframe / CAX::Extrude 通过 PrgFactory::WriteToScript 把 “K : ...”
//          字符串入队 .prg 脚本；ExtrudeParms(action="Cut") 表示布尔减（切除材料）。
// 算法演示：Point3D 的几何运算是原工程的核心算法之一（坐标、向量、夹角等）。
// ============================================================================
void DemoBuilder::DrillOneHole(Point3D center, double r)
{
    std::cout << "[DemoBuilder] 步骤3: 在 (" << center.GetX() << "," << center.GetY()
              << "," << center.GetZ() << ") 钻孔 R=" << r << std::endl;

    // 策略：圆形线框
    Circle *circle = new Circle(center, r);
    CAX::DrawWireframe(circle); // 命令入队：画圆
    delete circle;

    // 命令：拉伸切除（沿 -Z 方向贯穿，depth=inf 表示贯穿，见 Utils.h 中 inf 宏）
    ExtrudeParms cutParms({inf, 0}, Point3D(0, 0, -1), "Cut");
    CAX::Extrude(basePlate, cutParms); // 命令入队：布尔减
}

// ============================================================================
// ConcreteBuilder 步骤 4：矩形阵列孔
// 策略模式：RectPatternParms 是 Pattern 阵列策略的具体子类。
// 模板方法：Pattern::PatternOnPart 是固定骨架
//   GenerateInstruction(子类策略) → InitPrg → WriteToScript → ExecutePrg。
// ============================================================================
void DemoBuilder::PatternHolesByRect()
{
    std::cout << "[DemoBuilder] 步骤4: 矩形阵列孔 (3x3, 间距=管心距)" << std::endl;
    double pitch = 32.0; // 管心距，与 data.json 中 tubeCenterDistance 对应
    RectPatternParms rectParms(
        /*NX=*/3, /*DX=*/pitch,
        /*NY=*/3, /*DY=*/pitch,
        /*featureLabel=*/0,        // 0 表示由系统自动取最近一个特征
        /*patternRefSurface=*/"RFPL_TOP");
    Pattern::PatternOnPart(basePlate, &rectParms);
}

// ============================================================================
// ConcreteBuilder 步骤 5：圆形阵列孔
// 策略模式：CirclePatternParms 是另一种阵列策略，与 RectPatternParms 可相互替换。
// 客户端（本方法）持 PatternParms* 基类指针，不感知具体类型——开闭原则。
// ============================================================================
void DemoBuilder::PatternHolesByCircle()
{
    std::cout << "[DemoBuilder] 步骤5: 圆形阵列孔 (8 等分)" << std::endl;
    CirclePatternParms circleParms(
        /*N=*/8,
        /*center=*/Point3D(0, 0, 0),
        /*totalAngle=*/360.0,
        /*isTargetCenter=*/true,
        /*featureLabel=*/0,
        /*patternRefSurface=*/"RFPL_TOP");
    PatternParms *pParms = &circleParms; // 基类指针，策略可替换
    Pattern::PatternOnPart(basePlate, pParms);
}

// ============================================================================
// ConcreteBuilder 步骤 6：装配一根换热管（叶子零件挂到装配树）
// 组合模式：PartInstance 是叶子节点引用，可嵌套进任意层 Assembly。
// ============================================================================
void DemoBuilder::InstallOneCylinder()
{
    std::cout << "[DemoBuilder] 步骤6: 装配换热管 " << cylinder.GetPartName() << std::endl;
    Assembly::AddPart(assembly, cylinder, "Tube_001_Inst");
    CAX::PutAway(cylinder);
    CAX::GetOnto(cylinder);
}

// ============================================================================
// ConcreteBuilder 步骤 7：施加同轴约束
// PartDetail 继承体系（PartCenterLine 等 8 个子类）是约束的“零件细节”抽象，
// GetTypeString() 返回底层 K 命令需要的类型标识（如 "CL"）。
// 门面模式：Constrain::CoincidentCollinear 把“同轴”语义翻译成一组 K 命令序列。
// ============================================================================
void DemoBuilder::ConstrainCylinderToBase()
{
    std::cout << "[DemoBuilder] 步骤7: 施加换热管-底座同轴约束" << std::endl;
    PartInstance baseInst(basePlate, &assembly);
    PartInstance tubeInst(cylinder, &assembly);

    ConstarinPartData data;
    data.part1 = baseInst;
    data.detail1 = new PartCenterLine("CL_BASE");
    data.part2 = tubeInst;
    data.detail2 = new PartCenterLine("CL_TUBE");

    Constrain::CoincidentCollinear(data);

    delete data.detail1;
    delete data.detail2;
}

// ============================================================================
// 模板方法：装配骨架
// 固定步骤顺序：加载配置 → 初始化 → 装底座 → 钻孔(数据驱动) → 矩形阵列 → 圆形阵列
//              → 装换热管 → 施加约束。
// 每个步骤是可替换的钩子方法；若要演示不同型号，只需替换某几个步骤实现即可复用大部分逻辑
// （对应原工程中固定管板式/浮头式/U 型管式换热器复用 90%+ 建造逻辑的思路）。
// ============================================================================
void DemoBuilder::AutoRun()
{
    std::cout << "================ DemoBuilder::AutoRun 开始 ================" << std::endl;
    if (!LoadConfig(jsonFile))
    {
        std::cerr << "[DemoBuilder] 配置加载失败，终止。" << std::endl;
        return;
    }

    InitEnvironment();
    InstallOneBasePlate();

    // 数据驱动：按 JSON 中的管心坐标逐个钻孔
    double drillRadius = (tubeOuterRadius > 0 ? tubeOuterRadius : 12.5);
    if (tubeCenters.empty())
    {
        DrillOneHole(Point3D(0, 0, 0), drillRadius);
    }
    else
    {
        for (const auto &c : tubeCenters)
        {
            DrillOneHole(Point3D(c.first, c.second, 0), drillRadius);
        }
    }

    PatternHolesByRect();
    PatternHolesByCircle();
    InstallOneCylinder();
    ConstrainCylinderToBase();

    std::cout << "================ DemoBuilder::AutoRun 结束 ================" << std::endl;
    std::cout << "[DemoBuilder] 生成的 K 命令脚本见 ./output/demo*.prg" << std::endl;
}
