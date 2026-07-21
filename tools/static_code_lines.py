import os

def count_code_lines():
    """
    递归统计当前目录下 .h 和 .cpp 文件的代码总行数
    """
    # 初始化计数器
    total_lines = 0
    file_count = 0
    # 获取当前脚本所在目录
    current_dir = os.getcwd()
    
    print("=" * 50)
    print(f"开始统计 .h 和 .cpp 文件代码行数（递归统计）")
    print(f"当前统计目录：{current_dir}")
    print("=" * 50)
    print()

    # 递归遍历所有文件
    for root, dirs, files in os.walk(current_dir):
        for dir_name in dirs[:]:
            # 模糊匹配：目录名中任意位置包含keyword即过滤
            if "CMake" in dir_name or "rapidjson" in dir_name:
                dirs.remove(dir_name)
        for file in files:
            # 筛选 .h 和 .cpp 文件
            if file.endswith(('.h', '.cpp')):
                file_path = os.path.join(root, file)
                try:
                    # 打开文件并统计行数（兼容不同编码）
                    with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
                        lines = f.readlines()
                        line_count = len(lines)
                        total_lines += line_count
                        file_count += 1
                        # 打印单个文件的路径和行数
                        print(f"文件：{file_path} - 行数：{line_count}")
                except Exception as e:
                    print(f"读取文件失败：{file_path}，错误：{e}")

    # 输出统计结果
    print()
    print("=" * 50)
    print(f"统计完成！")
    print(f"总文件数：{file_count} 个")
    print(f"代码总行数：{total_lines} 行")
    print("=" * 50)

if __name__ == "__main__":
    count_code_lines()
    # 暂停窗口，方便查看结果（Windows下有效）
    input("\n按任意键退出...")