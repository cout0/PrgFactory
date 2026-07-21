import os
import re
from pathlib import Path

class CppToMermaid:
    def __init__(self, include_dir):
        """
        初始化解析器
        :param include_dir: C++ include文件夹路径
        """
        self.include_dir = Path(include_dir)
        # 匹配类定义（捕获类名、继承信息、类体）
        self.class_block_pattern = re.compile(
            r'class\s+(\w+)\s*(?::\s*([^{]+?))?\s*\{([^}]+)\}',
            re.IGNORECASE | re.DOTALL
        )
        # 匹配继承关系
        self.inherit_pattern = re.compile(
            r'(public|protected|private)\s+(\w+)',
            re.IGNORECASE
        )
        # 匹配访问修饰符块
        self.access_modifier_pattern = re.compile(
            r'(public|protected|private)\s*:\s*([^#]+?)(?=public:|protected:|private:|$)',
            re.IGNORECASE | re.DOTALL
        )
        # 匹配成员变量（支持static、类型、变量名）
        self.member_var_pattern = re.compile(
            r'(static\s+)?([a-zA-Z_][a-zA-Z0-9_:<>]*)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*(?:=.*?)?;',
            re.IGNORECASE
        )
        # 匹配成员函数（完整保留static、返回值、函数名、参数列表）
        self.member_func_pattern = re.compile(
            r'(static\s+)?([a-zA-Z_][a-zA-Z0-9_:<>]*)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\(([^)]*)\)\s*(?:const|noexcept)?\s*;',
            re.IGNORECASE | re.DOTALL
        )
        # 存储解析结果
        self.classes = {}  # {类名: {'inherit': [], 'public': {'vars':[], 'funcs':[]}, ...}}
        self.inheritance_map = {}  # {子类: 父类列表}

    def clean_code(self, code):
        """清理代码，移除注释、宏定义，保留关键语法"""
        # 移除单行注释
        code = re.sub(r'//.*?$', '', code, flags=re.MULTILINE)
        # 移除多行注释
        code = re.sub(r'/\*.*?\*/', '', code, flags=re.DOTALL)
        # 移除#define/#include等宏
        code = re.sub(r'#.*?$', '', code, flags=re.MULTILINE)
        # 替换换行和多余空格为单个空格（便于正则匹配）
        code = re.sub(r'\n+', ' ', code)
        code = re.sub(r'\s+', ' ', code)
        return code

    def parse_class_block(self, class_name, inherit_part, class_body):
        """解析单个类的代码块"""
        # 初始化类信息
        self.classes[class_name] = {
            'inherit': [],
            'public': {'vars': [], 'funcs': []},
            'protected': {'vars': [], 'funcs': []},
            'private': {'vars': [], 'funcs': []}
        }

        # 解析继承关系
        if inherit_part:
            inherit_matches = self.inherit_pattern.findall(inherit_part)
            for access, parent in inherit_matches:
                access = access.lower()
                parent = parent.strip()
                if parent:
                    self.classes[class_name]['inherit'].append((access, parent))
                    self.inheritance_map[class_name] = self.inheritance_map.get(class_name, []) + [parent]

        # 解析访问修饰符块
        modifier_blocks = self.access_modifier_pattern.findall(class_body)
        for access, content in modifier_blocks:
            access = access.lower()
            content = content.strip()
            if not content:
                continue

            # 解析成员变量（保留static关键字）
            var_matches = self.member_var_pattern.findall(content)
            for static_key, var_type, var_name in var_matches:
                static_key = static_key.strip() if static_key else ""
                var_type = var_type.strip()
                var_name = var_name.strip()
                var_str = f"{static_key} {var_type} {var_name}".strip()
                if var_str and var_str not in self.classes[class_name][access]['vars']:
                    self.classes[class_name][access]['vars'].append(var_str)

            # 解析成员函数（保留static和完整参数）
            func_matches = self.member_func_pattern.findall(content)
            for static_key, ret_type, func_name, params in func_matches:
                static_key = static_key.strip() if static_key else ""
                ret_type = ret_type.strip()
                func_name = func_name.strip()
                # 清理参数列表的多余空格
                params = re.sub(r'\s+', ' ', params.strip())
                # 拼接完整函数声明
                func_str = f"{static_key} {ret_type} {func_name}({params})".strip()
                if func_str and func_str not in self.classes[class_name][access]['funcs']:
                    self.classes[class_name][access]['funcs'].append(func_str)

    def parse_file(self, file_path):
        """解析单个头文件"""
        try:
            with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
                raw_content = f.read()
                content = self.clean_code(raw_content)
            
            # 查找所有类块
            class_matches = self.class_block_pattern.findall(content)
            for class_name, inherit_part, class_body in class_matches:
                class_name = class_name.strip()
                if not class_name:
                    continue
                
                print(f"  找到类: {class_name}")
                self.parse_class_block(class_name, inherit_part, class_body)
        
        except Exception as e:
            print(f"解析文件 {file_path} 时出错: {e}")

    def parse_all_files(self):
        """遍历并解析所有头文件"""
        if not self.include_dir.exists():
            print(f"错误：文件夹 {self.include_dir} 不存在")
            return
        
        # 查找所有头文件
        header_extensions = ['.h', '.hpp', '.hxx', '.hh']
        for file_path in self.include_dir.rglob('*'):
            if file_path.is_file() and file_path.suffix.lower() in header_extensions:
                print(f"\n正在解析: {file_path}")
                self.parse_file(file_path)

    def generate_mermaid(self):
        """生成排版整洁、保留完整信息的Mermaid类图代码"""
        mermaid_lines = [
            "classDiagram",
            "    %% 自动生成的C++类图",
            "    %% 访问权限：+public | #protected | -private"
        ]
        
        # Mermaid访问权限符号
        access_symbols = {
            'public': '+',
            'private': '-',
            'protected': '#'
        }
        
        # 添加每个类的详细成员（排版优化）
        for class_name, info in self.classes.items():
            # 类定义开始
            mermaid_lines.append(f"    class {class_name} {{")
            
            # 按访问权限分组输出，每组空一行分隔
            for access_type in ['public', 'protected', 'private']:
                members = info[access_type]
                symbol = access_symbols[access_type]
                
                # 跳过空的访问权限块
                if not members['vars'] and not members['funcs']:
                    continue
                
                # 添加访问权限注释（增强可读性）
                mermaid_lines.append(f"        %% {access_type} members")
                
                # 输出成员变量（每个单独一行）
                for var in members['vars']:
                    mermaid_lines.append(f"        {symbol} {var}")
                
                # 输出成员函数（每个单独一行，保留完整参数）
                for func in members['funcs']:
                    mermaid_lines.append(f"        {symbol} {func}")
                
                # 访问权限块之间添加空行分隔
                mermaid_lines.append("")
            
            # 移除最后一个空行，闭合类定义
            if mermaid_lines[-1] == "":
                mermaid_lines.pop()
            mermaid_lines.append(f"    }}")
            # 类之间添加空行分隔
            mermaid_lines.append("")
        
        # 移除最后一个空行，添加继承关系
        if mermaid_lines[-1] == "":
            mermaid_lines.pop()
        mermaid_lines.append("    %% 继承关系")
        for child, parents in self.inheritance_map.items():
            for parent in parents:
                mermaid_lines.append(f"    {child} --|> {parent}")
        
        # 拼接并确保每行格式统一
        mermaid_code = '\n'.join(mermaid_lines)
        # 清理多余的空行（保留单个空行分隔）
        mermaid_code = re.sub(r'\n{3,}', '\n\n', mermaid_code)
        return mermaid_code

    def run(self, output_file="class_diagram.mmd"):
        """执行完整流程"""
        print(f"开始解析文件夹: {self.include_dir}")
        self.parse_all_files()
        
        if not self.classes:
            print("\n未解析到任何类定义，请检查：")
            print("1. include文件夹路径是否正确")
            print("2. 头文件是否有标准的类定义格式")
            return
        
        # 生成并输出排版后的Mermaid代码
        mermaid_code = self.generate_mermaid()
        
        print("\n=== 生成的Mermaid类图代码（自动排版）===")
        print(mermaid_code)
        
        # 保存到文件
        with open(output_file, 'w', encoding='utf-8') as f:
            f.write(mermaid_code)
        print(f"\n✅ Mermaid代码已保存到: {output_file}")


# 主程序入口
if __name__ == "__main__":
    # 请修改为你的C++ include文件夹实际路径
    INCLUDE_DIRECTORY = "./include"  # 例如："D:/project/include"
    
    converter = CppToMermaid(INCLUDE_DIRECTORY)
    converter.run()