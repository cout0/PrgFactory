# PrgFactory（简化版演示项目）

> ⚠️ **这是一个简化版的演示项目，仅作展示用途，不是完整产品。**
> 它从原工程中提取**核心算法、设计结构与思路**，去掉庞大的行业专用业务逻辑
> （管壳式换热器 `GSSJ` 全套装配流程，约 8 万行业务代码），保留承载设计模式与建模算法的骨架，
> 使任何人都能在一个最小可运行的项目里读懂 PrgFactory 是怎么工作的。

---

## 1. 这个项目是做什么的

PrgFactory 是一个 **C++ CAD 建模脚本生成器**。它的核心业务是：

1. 读取换热器零件配置 JSON（布管坐标、半径、折流板等参数）；
2. 自动把这些参数翻译成 **CAX 软件可执行的 K 命令脚本**（`.prg` 文件）；
3. 可选地通过 **OI CORBA 接口**直接调用 CAX 内核执行这些脚本，完成真实建模。

一句话概括设计思路：**把“人点鼠标建模型”这件事，抽象成“数据驱动生成文本命令队列”**，
从而实现换热器参数化、自动化建模。

本项目（demo）只做第 1、2 步的演示——**离线生成 `.prg` 脚本**，不依赖任何商用 CAD SDK，
所以你在任何装了 C++17 编译器的机器上都能跑起来并看到结果。

---

## 2. demo 与原工程的区别

| 维度 | 原工程 `PrgFactory` | 本 demo `PrgFactory` |
|------|----------------------------|---------------------------|
| 应用层 | `GSSJ` 管壳式换热器全套装配（壳体/管板/折流板/换热管/拉杆/滑道…，`Modeling.cpp` ≈ 8 万行） | `DemoBuilder` 最小装配（底座 + 钻孔 + 阵列 + 换热管 + 约束，≈ 200 行） |
| 运行模式 | 离线落盘 + 在线 OI CORBA 执行（`#ifdef OI_MODE`） | **仅离线落盘**（不定义 `OI_MODE`，无需任何商用 SDK） |
| 脚本输出 | `C:\tmp\tmp*.prg`（固定临时目录） | `./output/demo*.prg`（工程内可见，自动建目录） |
| 第三方依赖 | RapidJSON + OI SDK（在线时） | 仅 RapidJSON（header-only，已内置） |
| 配套工具 | 3 个 Python 工具 | 同样 3 个 Python 工具（见 `tools/`） |
| 设计模式 | 7 个 GoF 模式 | **同样 7 个 GoF 模式**，原样保留 |

**保留不变**的是承载设计模式与算法的核心层：领域模型、门面层、基础设施层、几何算法（`Point3D`/`Transform`）。
**唯一替换**的是把庞大的 `GSSJ` 应用层换成可读的 `DemoBuilder`，用同一个流程骨架演示相同的 7 个设计模式。

---

## 3. 目录结构

```
PrgFactory/
├── include/                  # 头文件（领域模型 + 门面 + 基础设施）
│   ├── rapidjson/            # 第三方 header-only JSON 库（基础设施层）
│   ├── Point3D.h             # 三维点 / 向量几何算法（夹角、旋转、平行判定…）
│   ├── Transform.h           # 4x3 坐标变换矩阵（求逆、点变换）
│   ├── Plane.h               # 平面（法向量 + 中心点）
│   ├── Wireframe.h           # 线框策略基类（策略模式）
│   ├── Circle.h / Polygon.h  # 线框具体策略（圆 / 多边形）
│   ├── PartDetail.h          # 零件细节继承体系（顶点/中心线/面…，8 个子类）
│   ├── Part.h                # 零件（叶子节点）+ PartInstance（装配实例）
│   ├── Assembly.h            # 装配体（组合模式容器节点）
│   ├── ExtrudeParms.h        # 拉伸参数（含布尔动作→K命令映射）
│   ├── GrooveParms.h         # 坡口参数
│   ├── Pattern.h             # 阵列策略基类 + Rect/Circle 具体策略
│   ├── FeatureData.h         # 特征数据
│   ├── PrgFactory.h          # 脚本门面（Init/Write/Execute）
│   ├── CAX.h                 # CAD 操作门面（PutAway/Extrude/DrawWireframe…）
│   ├── Constrain.h           # 约束门面（同轴/共线/线性/锁定）
│   ├── Catalog.h             # 标准件目录门面
│   ├── JsonUtils.h           # JSON 工具（RapidJSON 封装）
│   ├── Utils.h               # 通用工具（eps/inf/PI 宏、计时）
│   └── DemoBuilder.h         # 【新】简化版应用层（建造者+模板方法）
├── src/                      # 实现文件（与 include 一一对应）
│   └── DemoBuilder.cpp       # 【新】演示装配骨架实现
├── tools/                    # 配套 Python 工具
│   ├── function_extract.py   # 提取 C++ 头文件静态函数 → Markdown
│   ├── class_diagram.py      # 生成 Mermaid 类图
│   ├── static_code_lines.py  # 统计 .h/.cpp 代码行数
│   └── README_tools.md       # 工具说明
├── main.cpp                  # 【新】demo 入口：运行装配并打印生成的 .prg
├── data.json                 # 换热器布管配置样例（来自原工程）
├── CMakeLists.txt            # 离线编译配置（C++17，无 OI SDK）
├── ARCHITECTURE.md           # 设计模式与算法详解
└── README.md                 # 本文件
```

---

## 4. 如何编译运行

### 依赖
- **C++17 编译器**（MSVC / GCC / Clang 均可）
- **CMake ≥ 3.5**
- **Python 3**（仅运行 `tools/` 下脚本时需要，编译运行 demo 不需要）

### 编译（以 CMake 为例）

```bash
cd PrgFactory
cmake -B build -S .
cmake --build build --config Release
```

> 也可直接用编译器命令行编译，例如 MSVC：
> `cl /std:c++17 /utf-8 /EHsc /I include main.cpp src\*.cpp`
> （注意：src 下所有 `.cpp` 都要参与编译）

### 运行

```bash
# 在 demo 工程根目录运行（data.json 在此目录）
./build/Release/PrgFactory.exe        # Windows
# 或
./build/PrgFactory                     # Linux/macOS
```

### 预期结果

程序会：
1. 读取 `data.json`，加载壳内半径、管外半径与若干管心坐标；
2. 走一遍 `DemoBuilder::AutoRun()` 装配骨架，生成若干 `./output/demo*.prg` 脚本；
3. 把它们合并成 `./output/demo_all.prg`；
4. 在控制台打印合并后的 **K 命令脚本**。

你会看到形如这样的 K 命令（节选）：

```
# ===== demo0.prg =====
K : $
K : $/ta MM
K : $
# ===== demo1.prg =====
K : $
K : $/do df
K : WBF
...
# ===== demo2.prg =====     （画圆线框 —— 策略模式：Circle）
K : $/cr m3 c
K : R
K : KEY
K : -22,50,0
K : 12.5
K : DON
K : $
# ===== demo3.prg =====     （拉伸切除 —— 命令模式：Cut）
K : $
K : $/cr x3d
K : LAB
K : BasePlate
K : C;C0
K : DON
K : DV AV 0,0,-1
K : !CO BM C
K : !EL L1M T
K : Okay
...
```

这就是 CAX 软件最终会逐行执行的建模脚本。**在在线模式（原工程定义 `OI_MODE`）下，这些脚本会被
发送到 CAX 内核真实执行，生成三维模型；demo 只落盘不执行。**

---

## 5. 核心设计思路（一分钟看懂）

```
            数据(data.json)
                 │  JsonUtils/RapidJSON 解析
                 ▼
        ┌─────────────────────┐
        │  应用层 DemoBuilder  │  建造者 + 模板方法
        │  AutoRun() 步骤骨架  │  （定义“先装什么后装什么”）
        └─────────┬───────────┘
                  │  调用语义化接口
        ┌─────────▼───────────┐
        │   门面层 CAX/Prg…    │  门面模式（屏蔽底层细节）
        └─────────┬───────────┘
                  │  拼接 “K : …” 字符串
        ┌─────────▼───────────┐
        │   命令队列 .prg      │  命令模式（可排队/回放/存档）
        └─────────┬───────────┘
                  │  #ifdef OI_MODE 二选一  —— 适配器模式
        ┌─────────▼───────────┐
        │ 离线：落盘文件        │  在线：OI CORBA 发送到 CAD 内核
        └─────────────────────┘
```

中间还穿插：**策略模式**（选哪种阵列/线框算法）、**组合模式**（装配树）、
以及 `Point3D`/`Transform` 的几何算法。

> 详细的设计模式与算法说明见 [ARCHITECTURE.md](ARCHITECTURE.md)。

---

## 6. 配套工具（tools/）

三个 Python 工具原样来自原工程，用于辅助阅读代码：

| 工具 | 作用 | 运行 |
|------|------|------|
| `function_extract.py` | 扫描 `include/` 提取所有静态函数声明 → `static_functions.md` | `python tools/function_extract.py` |
| `class_diagram.py` | 解析头文件生成 Mermaid 类图 → `class_diagram.mmd` | `python tools/class_diagram.py` |
| `static_code_lines.py` | 递归统计 `.h/.cpp` 行数 | `python tools/static_code_lines.py` |

详见 [tools/README_tools.md](tools/README_tools.md)。

---

## 7. 重要说明与免责

- **本 demo 只做展示**：生成的 `.prg` 中，部分依赖“探查当前模型”的值（如曲线编号、特征标签、装配层级）
  在离线模式下取默认值（0 或空字符串）。这是原工程在无 CAD 内核时的固有行为，不影响演示“命令如何生成”。
- **`PutAway`/`GetOnto`/`Catalog` 在离线模式下不产生 K 命令**：它们是 CAD 服务器侧操作，
  demo 仅演示调用链；真正生成可见 K 命令的是 `DrawWireframe`/`Extrude`/`Pattern`/`Constrain`。
- 完整、可真实驱动机床级 CAD 内核的实现，请使用原工程并配置 OI SDK。
