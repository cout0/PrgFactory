# 配套工具说明 (tools/)

本目录下三个 Python 工具原样来自原工程 `PrgFactory-master`，用于辅助阅读和理解 C++ 代码结构。
它们与 demo 的编译运行无关，仅在需要时手动运行。

> 运行前提：Python 3.x，无需第三方库（仅用标准库）。
> 运行方式：在 `PrgFactory-demo/` 根目录下执行（脚本内默认相对路径 `./include` 指向 demo 的头文件目录）。

---

## 1. function_extract.py — 提取静态函数清单

**作用**：扫描 `include/` 下所有 C++ 头文件，用正则解析类块与访问修饰符块，提取所有 `static` 成员函数，
格式化为 `返回类型 类名::函数名(参数)`，输出到 `static_functions.md`（Markdown 表格）。

**用途**：快速浏览门面层（CAX/PrgFactory/Constrain/Catalog）对外暴露的全部静态接口。

**运行**：
```bash
python tools/function_extract.py
```
**产出**：`static_functions.md`（约 70 个静态函数声明）。

**示例输出片段**：
```
| void CAX::CleanView() |
| bool CAX::PutAway(Part part) |
| void CAX::Extrude(Part part, ExtrudeParms parms, std::string workbenchName="") |
```

> 注：该工具基于正则，会把 `#ifdef OI_MODE` 块内的 `static OI_Server_var Utils::GetOIServer()` 也提取出来，
> 这是已知的简单实现限制（不影响阅读）。

---

## 2. class_diagram.py — 生成 Mermaid 类图

**作用**：解析 `include/` 下头文件，识别类定义、继承关系、成员变量与成员函数，生成 Mermaid `classDiagram` 语法的 `.mmd` 文件。

**用途**：在支持 Mermaid 的 Markdown 查看器（VS Code、GitHub、Typora 等）中可视化类继承体系，
直观看到 `Wireframe→Circle/Polygon`、`PatternParms→Rect/CirclePatternParms`、`PartDetail→8 子类` 等策略/继承结构。

**运行**：
```bash
python tools/class_diagram.py
```
**产出**：`class_diagram.mmd`。

> 注：该工具会一并解析 `include/rapidjson/` 下的类（rapidjson 自身的类会出现在图中）。
> 若只关心业务类，可在结果中忽略 `Generic*` / `PrettyWriter` 等 rapidjson 类。

---

## 3. static_code_lines.py — 统计代码行数

**作用**：递归统计当前目录下所有 `.h` / `.cpp` 文件行数（自动跳过名字含 `CMake` 或 `rapidjson` 的目录），
逐文件打印行数并汇总总数。

**用途**：评估 demo 规模、对比原工程体量。

**运行**：
```bash
python tools/static_code_lines.py
```
**产出**：控制台输出（逐文件 + 汇总）。

**示例输出片段**：
```
文件：...\include\CAX.h - 行数：43
文件：...\src\CAX.cpp - 行数：690
...
统计完成！
总文件数：43 个
代码总行数：4314 行
```

---

## 工具与设计模式的关系

- `function_extract.py` 帮你快速看到 **门面模式** 的全部对外接口；
- `class_diagram.py` 帮你可视化 **策略 / 组合 / 模板方法** 模式背后的继承体系；
- `static_code_lines.py` 帮你量化 demo 与原工程的规模差异。

三者配合 [../ARCHITECTURE.md](../ARCHITECTURE.md) 阅读，可在不逐行读源码的情况下建立整体认知。
