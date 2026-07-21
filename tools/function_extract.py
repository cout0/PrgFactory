import os
import re
from pathlib import Path
from typing import List, Dict

class CppStaticFunctionToMD:
    """提取C++头文件静态函数，生成仅包含 类名::函数名(参数) 格式的Markdown文件"""
    def __init__(self, include_dir: str):
        self.include_dir = Path(include_dir).absolute()
        self.static_functions: List[str] = []  # 存储格式化后的函数声明
        
        # 正则：匹配类块（类名 + 类体）
        self.class_block_pattern = re.compile(
            r'class\s+(\w+)\s*\{([^}]+)\}',
            re.IGNORECASE | re.DOTALL
        )
        # 正则：匹配访问修饰符块
        self.access_modifier_pattern = re.compile(
            r'(public|protected|private)\s*:\s*([^#]+?)(?=public:|protected:|private:|$)',
            re.IGNORECASE | re.DOTALL
        )
        # 正则：匹配静态函数 - 仅捕获返回值、函数名、参数（用于拼接目标格式）
        self.static_func_pattern = re.compile(
            r'static\s+([a-zA-Z_][a-zA-Z0-9_:<>]*)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\(([^)]*)\)\s*(?:const|noexcept)?\s*;',
            re.IGNORECASE | re.DOTALL
        )

    def clean_code(self, code: str) -> str:
        """清理代码：移除注释、宏定义"""
        code = re.sub(r'//.*?$', '', code, flags=re.MULTILINE)  # 单行注释
        code = re.sub(r'/\*.*?\*/', '', code, flags=re.DOTALL)   # 多行注释
        code = re.sub(r'#.*?$', '', code, flags=re.MULTILINE)    # 宏定义
        code = re.sub(r'\s+', ' ', code)                         # 多余空格
        return code

    def parse_file(self, file_path: Path):
        """解析单个头文件，提取并格式化静态函数"""
        try:
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
                clean_content = self.clean_code(f.read())
            
            # 查找所有类块
            class_matches = self.class_block_pattern.findall(clean_content)
            for class_name, class_body in class_matches:
                class_name = class_name.strip()
                if not class_name:
                    continue
                
                # 解析访问修饰符块内的静态函数
                modifier_blocks = self.access_modifier_pattern.findall(class_body)
                for _, content in modifier_blocks:
                    content = content.strip()
                    if not content:
                        continue
                    
                    # 提取静态函数并格式化为 类型 类名::函数名(参数)
                    func_matches = self.static_func_pattern.findall(content)
                    for ret_type, func_name, params in func_matches:
                        # 清理参数列表空格
                        params = re.sub(r'\s+', ' ', params.strip())
                        # 拼接成目标格式：void CAX::function(parmesan, ...)
                        formatted_func = f"{ret_type.strip()} {class_name}::{func_name.strip()}({params})"
                        self.static_functions.append(formatted_func)
            
            if class_matches:
                print(f"✅ 解析 {file_path.name}: 找到 {len(class_matches)} 个类")
        
        except Exception as e:
            print(f"❌ 解析 {file_path} 出错: {str(e)}")

    def parse_all_files(self):
        """遍历所有头文件批量解析"""
        if not self.include_dir.exists():
            raise FileNotFoundError(f"头文件文件夹不存在: {self.include_dir}")
        
        # 匹配所有头文件
        header_exts = ['.h', '.hpp', '.hxx', '.hh']
        header_files = [f for f in self.include_dir.rglob('*') 
                        if f.is_file() and f.suffix.lower() in header_exts]
        
        if not header_files:
            print(f"⚠️ 在 {self.include_dir} 中未找到任何头文件")
            return
        
        print(f"📁 共找到 {len(header_files)} 个头文件，开始解析...\n")
        for file in header_files:
            self.parse_file(file)

    def generate_md_file(self, output_md: str = "static_functions.md"):
        """生成仅包含目标格式的Markdown文件"""
        if not self.static_functions:
            print("\n📭 未提取到任何静态函数")
            return
        
        # 生成Markdown内容（每个函数单独一行，无多余信息）
        md_content = "# C++ 静态函数列表\n\n"
        md_content += "| 静态函数声明 |\n"
        md_content += "|--------------|\n"
        for func in self.static_functions:
            md_content += f"| {func} |\n"
        
        # 写入Markdown文件
        with open(output_md, 'w', encoding='utf-8') as f:
            f.write(md_content)
        
        # 控制台输出结果
        print("\n=== 提取的静态函数（目标格式）===")
        for idx, func in enumerate(self.static_functions, 1):
            print(f"{idx}. {func}")
        
        print(f"\n💾 Markdown文件已生成: {Path(output_md).absolute()}")
        print(f"📊 总计提取到 {len(self.static_functions)} 个静态函数")

    def run(self, output_md: str = "static_functions.md"):
        """执行完整流程"""
        try:
            self.parse_all_files()
            self.generate_md_file(output_md)
        except Exception as e:
            print(f"\n❌ 程序执行失败: {str(e)}")


# 主程序入口
if __name__ == "__main__":
    # 配置：修改为你的C++头文件文件夹路径
    INCLUDE_DIRECTORY = "./include"  # 例如 "D:/project/include"
    OUTPUT_MD = "static_functions.md"

    # 运行提取器
    extractor = CppStaticFunctionToMD(INCLUDE_DIRECTORY)
    extractor.run(OUTPUT_MD)
    