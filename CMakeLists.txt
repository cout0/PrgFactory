cmake_minimum_required(VERSION 3.5)
set(PrgFactory "PrgFactory-demo")
project(${PrgFactory} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 简化版 demo：始终以“离线落盘”模式编译，不定义 OI_MODE，不依赖任何商用 CAD SDK。
# 如需对接真实的 OI CAD 内核（在线执行），请使用原工程 PrgFactory-master 并开启 OI_MODE。
# set(OI_MODE ON)

if(OI_MODE)
    add_compile_definitions(OI_MODE)
endif()

include_directories(
    ${PROJECT_SOURCE_DIR}/include
)

if(OI_MODE)
    # 在线模式需要 OI SDK 头文件与库（原工程路径），demo 不提供
    message(FATAL_ERROR "demo 不支持 OI_MODE 在线编译，请使用原工程 PrgFactory-master。")
endif()

# 收集 src 下所有源文件 + main.cpp
aux_source_directory(${PROJECT_SOURCE_DIR}/src SOURCES_FILES)
set(SOURCES
    "${PROJECT_SOURCE_DIR}/main.cpp"
    ${SOURCES_FILES}
)

add_executable(${PrgFactory} ${SOURCES})

if(MSVC)
    # 强制编译器使用 UTF-8 编码解析源文件
    add_compile_options("/utf-8")
    # 关闭警告，便于演示编译输出干净（原工程同样做法）
    add_compile_options("/w")
endif()
