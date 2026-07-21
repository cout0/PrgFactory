# PrgFactory-demo 架构与算法说明

本文档解释 demo 项目如何用 **7 个 GoF 设计模式** + **几何算法** 实现“数据驱动生成 CAD 建模脚本”。
demo 与原工程 `PrgFactory-master` 共享同一套架构，只是把行业专用业务层（`GSSJ`）换成了最小演示层（`DemoBuilder`）。

---

## 1. 分层架构

```
┌─────────────────────────────────────────────────────┐
│  应用层 (Application)                                │
│   DemoBuilder —— 建造者模式的承载层（对应原工程 GSSJ） │
├─────────────────────────────────────────────────────┤
│  门面层 (Facade Layer = GoF 门面模式统一入口)         │
│   CAX / PrgFactory / Constrain / Catalog            │
├─────────────────────────────────────────────────────┤
│  领域模型层 (Domain Model)                           │
│   Assembly / Part / Pattern / Wireframe 继承体系     │
│   PartDetail 零件细节继承体系                        │
├─────────────────────────────────────────────────────┤
│  基础设施层 (Infrastructure)                         │
│   JsonUtils / Utils / RapidJSON 第三方库             │
└─────────────────────────────────────────────────────┘
```

> “门面(Facade)”是 GoF 设计模式术语，指子系统统一访问入口，**与 GUI 视觉外观无关**。

---

## 2. GoF 设计模式落地

### 2.1 策略模式 (Strategy)
**定义**：把一系列算法各自封装、可相互替换，使算法独立于客户端变化。

**demo 体现**：
- `Wireframe`（线框策略）基类定义 `GenerateInstruction()`；`Circle`（圆形线框）、`Polygon`（多边形线框）是两种具体策略。
  demo 的 `DemoBuilder::DrillOneHole` 用 `Circle` 生成画圆 K 命令。
- `PatternParms`（阵列策略）基类定义 `GenerateInstruction(Part)`；`RectPatternParms`（矩形阵列）、`CirclePatternParms`（圆形阵列）是两种具体策略。
  demo 的 `PatternHolesByRect` / `PatternHolesByCircle` 分别用两者，且后者用 `PatternParms*` 基类指针持有——**客户端不感知具体类型**。

**代码位置**：
- 线框策略：[Wireframe.h](include/Wireframe.h)、[Circle.cpp](src/Circle.cpp)、[Polygon.cpp](src/Polygon.cpp)
- 阵列策略：[Pattern.h](include/Pattern.h)、[RectPatternParms.cpp](src/RectPatternParms.cpp)、[CirclePatternParms.cpp](src/CirclePatternParms.cpp)
- 调用方：[DemoBuilder.cpp](src/DemoBuilder.cpp) `DrillOneHole` / `PatternHolesByRect` / `PatternHolesByCircle`

### 2.2 门面模式 (Facade)
**定义**：为子系统中一组接口提供一致的高层界面。

**demo 体现**：
- **CAX 门面**：`CAX::Extrude`、`CAX::DrawWireframe`、`CAX::PutAway` 等语义化接口，客户端不接触底层 K 命令拼接或 OI CORBA 指针。
- **PrgFactory 门面**：`PrgFactory::InitPrg` / `WriteToScript` / `ExecutePrg` 封装脚本文件生命周期，客户端不管理 `std::ofstream`。
- **Constrain 门面**：`Constrain::CoincidentCollinear` 把“同轴”语义翻译成一组 K 命令，屏蔽约束参数计算。
- **Catalog 门面**：标准件目录查表（在线模式生效）。

**代码位置**：[CAX.h](include/CAX.h)、[PrgFactory.cpp](src/PrgFactory.cpp)、[Constrain.cpp](src/Constrain.cpp)

### 2.3 模板方法模式 (Template Method)
**定义**：定义算法骨架，把某些步骤延迟到子类。

**demo 体现**：
- `Pattern::PatternOnPart` 是固定骨架：`GenerateInstruction(子类策略) → InitPrg → WriteToScript → ExecutePrg`，具体阵列算法延迟到 `RectPatternParms` / `CirclePatternParms` 实现。
- **`DemoBuilder::AutoRun()` 是整个装配流程的顶层模板方法**：骨架固定为
  `LoadConfig → InitEnvironment → InstallOneBasePlate → DrillOneHole → PatternHolesByRect → PatternHolesByCircle → InstallOneCylinder → ConstrainCylinderToBase`，
  每个 `InstallOneXXX` / `DrillXXX` 是可替换的钩子方法。不同型号只需替换个别步骤即可复用大部分逻辑。

**代码位置**：[Pattern.cpp](src/Pattern.cpp)、[DemoBuilder.cpp](src/DemoBuilder.cpp) `AutoRun`

### 2.4 组合模式 (Composite)
**定义**：将对象组合成树形结构以表示“部分-整体”层次，使单个对象与组合对象使用一致。

**demo 体现**：
- `Assembly`（容器节点）持有零件列表；`Part` / `PartInstance`（叶子节点）可挂到任意层装配下。
- demo 的 `InstallOneBasePlate` / `InstallOneCylinder` 用 `Assembly::AddPart` 把叶子挂到装配树根节点。
- 机械 BOM 天然是树形：装配体 = {底座 + 换热管 + …}，本模式完美匹配。

**代码位置**：[Assembly.h](include/Assembly.h)、[Assembly.cpp](src/Assembly.cpp)

### 2.5 适配器模式 (Adapter)
**定义**：将一个类的接口转换成客户希望的另一个接口，使不兼容的类能一起工作。

**demo 体现**（编译期类适配器变体）：
同一套门面接口要对接两套不兼容的底层：
- **在线 Target**：OI CORBA CAD 服务器（需 5 级指针导航 `GetOIServer → GetActiveModelFile → GetBins → GetParts → GetWorkbenchServer`）。
- **离线 Adaptee**：本地文件系统（`std::ofstream` 把 `.prg` 落盘即可）。

通过 `#ifdef OI_MODE` 条件编译，在门面方法内展开两个分支之一，**同一套签名在两种环境下都能链接，客户端零改动**。
demo 默认走离线分支（落盘）。

**代码位置**：[CAX.cpp](src/CAX.cpp) `PutAway`/`GetOnto`、[PrgFactory.cpp](src/PrgFactory.cpp) `ExecutePrg` 的 `#ifdef OI_MODE` 分支

### 2.6 命令模式 (Command)
**定义**：把请求封装为对象，使请求可排队、记录日志、支持撤销。

**demo 体现**（隐式文本命令变体）：
- 每条 CAX 操作被序列化为一行 `"K : ..."` 字符串，它就是 Command 的文本形态——自包含操作码、对象、参数。
- 命令按时间顺序追加写入 `.prg`，相当于 `MacroCommand`（命令队列）；CAX 加载 `.prg` 时按行批量执行。
- 天然支持 **队列化**（写入即排队，可延后执行）与 **日志/回放**（纯文本可永久存档、任意环境复现）。
- demo 的 `main.cpp` 进一步把多个 `demo*.prg` 合并成单个 `demo_all.prg`，直观展示“命令队列”概念。

**代码位置**：命令生成见 [CAX.cpp](src/CAX.cpp) `Extrude`/`DrawWireframe`、[Pattern.cpp](src/Pattern.cpp)；入队见 [PrgFactory.cpp](src/PrgFactory.cpp)

### 2.7 建造者模式 (Builder)
**定义**：将复杂对象的构建与表示分离，使同样构建过程可创建不同表示。

**demo 体现**：
- **Director（指挥者）**：`DemoBuilder::AutoRun()` 定义“先装什么、后装什么”的步骤顺序。
- **ConcreteBuilder（具体建造者）**：每个 `InstallOneXXX` / `DrillXXX` 封装某零件的具体 K 命令序列。
- **Product（产品）**：两种等价表示——离线模式产出 `.prg` 脚本文件；在线模式产出 CAD 中真实加载好的装配体。
  同样的 Director 步骤链通过 2.5 适配器编译开关得到两种表示。

**代码位置**：[DemoBuilder.h](include/DemoBuilder.h)、[DemoBuilder.cpp](src/DemoBuilder.cpp)

### 多模式协作（demo 钻孔阵列流程）

```
建造者 (DemoBuilder::AutoRun)            定义步骤顺序
 ├─ 策略 (Circle/RectPatternParms)       选算法
 ├─ 模板方法 (PatternOnPart)             固定骨架
 ├─ 命令 (累积 "K : ..." 入队 .prg)      文本命令
 ├─ 门面 (CAX::Extrude, PrgFactory)      统一入口
 └─ 适配器 (#ifdef OI_MODE)              执行/落盘二选一
```

---

## 3. 核心算法（几何与数据）

设计模式是“骨架”，算法是“肌肉”。demo 保留了原工程的核心几何算法：

### 3.1 三维点 / 向量算法 — `Point3D`
- `AngleWithAxis(vec, idx)`：向量与坐标轴夹角（反三角 + 浮点越界保护）。
- `RotatePoints(points, center, angle)`：绕中心点旋转一组点（平移→旋转矩阵→逆平移）。
- `IsVectorParallel(v1, v2)`：叉积判零判平行。
- `GetPerpendicularVector()`：求垂直向量。
- `operator+/-/==`：向量运算，带 `eps` 容差比较。

**代码位置**：[Point3D.h](include/Point3D.h)、[Point3D.cpp](src/Point3D.cpp)

### 3.2 坐标变换矩阵 — `Transform`
- 4×3 矩阵（3×3 旋转 R + 1×3 平移 T）。
- `Inverse()`：逆变换 = 旋转矩阵转置 `R^T` + 逆平移 `-R^T·T`。
- `ApplyTransform(point)`：列优先矩阵的 3D 点变换。

**代码位置**：[Transform.h](include/Transform.h)、[Transform.cpp](src/Transform.cpp)

### 3.3 K 命令生成算法
- `ExtrudeParms::ActionToExtrudeIns`：布尔动作枚举 → K 命令操作码映射（Join→`!CO BM J`、Cut→`!CO BM C`、Intersect→`!CO BM I`…）。
- `Circle::GenerateInstruction` / `Polygon::GenerateInstruction`：线框 → 画线 K 命令。
- `RectPatternParms::GenerateInstruction` / `CirclePatternParms::GenerateInstruction`：阵列参数 → 阵列 K 命令。
- 贯穿判定：`depth == inf (1e10)` 时生成贯穿指令 `!EL LxM T`，否则生成定深指令 `!EL LxK <depth>`。

### 3.4 数据驱动算法
- `JsonUtils::ParseJson` / `SplitXY`：RapidJSON 解析 + `"x,y"` 字符串→数值对。
- demo 的 `DemoBuilder::LoadConfig` 读取 `data.json` 的壳内半径、管外半径、管心坐标，
  再用管心坐标驱动 `DrillOneHole` 循环——演示“参数化建模”思路。

---

## 4. demo 运行时序

```
main()
 └─ DemoBuilder::AutoRun()                       [模板方法：装配骨架]
     ├─ LoadConfig("data.json")                  [基础设施：JSON 解析]
     ├─ InitEnvironment()                        [门面：CAX::SwitchDesignMode/CleanView → demo0/1.prg]
     ├─ InstallOneBasePlate()                    [组合：AddPart；门面：PutAway/GetOnto（离线无K命令）]
     ├─ DrillOneHole(管心, 管外半径) ×N           [策略：Circle；命令：DrawWireframe+Extrude → demo2..7.prg]
     ├─ PatternHolesByRect()                     [策略：RectPatternParms；模板方法：PatternOnPart → demo8.prg]
     ├─ PatternHolesByCircle()                   [策略：CirclePatternParms；模板方法：PatternOnPart → demo9.prg]
     ├─ InstallOneCylinder()                     [组合：AddPart]
     └─ ConstrainCylinderToBase()                [PartDetail体系：PartCenterLine；门面：Constrain → demo10.prg]
 └─ MergeGeneratedScripts()                      [命令队列合并 → output/demo_all.prg]
```

每个 `CAX::XXX()` 内部都是：`PrgFactory::InitPrg()`（开文件）→ `WriteToScript("K : …")`（入队）→ `ExecutePrg()`（落盘/在线执行）。

---

## 5. 与原工程的对照表

| 设计模式 | 原工程典型实现 | demo 对应实现 |
|---------|---------------|--------------|
| 策略 Strategy | Pattern 4 种阵列 + Wireframe 2 种挖槽 | 同（Circle/Rect/CirclePatternParms） |
| 门面 Facade | CAX / PrgFactory / Constrain / Catalog | 原样保留 |
| 模板方法 Template | PatternOnPart / DrawAndExtrude / GSSJ::AutoRun | PatternOnPart / **DemoBuilder::AutoRun** |
| 组合 Composite | Assembly + PartInstance 装配树 | 原样保留 |
| 适配器 Adapter | `#ifdef OI_MODE` 双模式 | 原样保留（默认离线） |
| 命令 Command | `"K : …"` + .prg 队列 | 原样保留 + 合并展示 |
| 建造者 Builder | GSSJ AutoRun(Director) + InstallOneXXX | **DemoBuilder AutoRun + InstallOneXXX** |

> 原工程完整的 GoF 模式分析见 `PrgFactory-master/design_patterns.md`。
