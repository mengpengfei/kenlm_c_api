cmake_minimum_required(VERSION 3.10)
project(kenlm_c_cpi)

set(CMAKE_CXX_STANDARD 17)

#add_compile_definitions(KENLM_MAX_ORDER=6)
add_definitions(-DKENLM_MAX_ORDER=6)
# 添加 KenLM 头文件搜索路径（KenLM 源码根目录）
include_directories(/data/code/kenlm)
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(
        ${PROJECT_SOURCE_DIR}/cppjieba/include
        ${PROJECT_SOURCE_DIR}/cppjieba/deps/limonp/include
)

# 添加 KenLM 库文件搜索路径（编译生成的 .a 或 .so 所在目录）
link_directories(/data/code/kenlm/build/lib)
file(GLOB_RECURSE SRC_LIST ${PROJECT_SOURCE_DIR}/src/*.cpp)

add_library(dmgkenlm SHARED ${SRC_LIST})

# 定义 KENLM_MAX_ORDER（必须）
#target_compile_definitions(dmgkenlm PRIVATE KENLM_MAX_ORDER=6)

# 链接 KenLM 库及依赖的系统库
target_link_libraries(dmgkenlm
        kenlm                     # 对应 libkenlm.a 或 libkenlm.so
        kenlm_util                # 对应 libkenlm_util.a
        z                         # zlib
        lzma                      # liblzma
        bz2                       # libbz2
        pthread                   # 多线程支持
)


# 设置库的版本号（可选）
set_target_properties(dmgkenlm PROPERTIES
        VERSION 1.0.0
        SOVERSION 1
)

# 将头文件安装到标准目录（可选）
install(TARGETS dmgkenlm
        LIBRARY DESTINATION ${PROJECT_SOURCE_DIR}/install/lib
#        PUBLIC_HEADER DESTINATION ${PROJECT_SOURCE_DIR}/install/include
)
file(GLOB HEADER_FILES ${PROJECT_SOURCE_DIR}/include/*.h)
install(FILES ${HEADER_FILES} DESTINATION ${PROJECT_SOURCE_DIR}/install/include)

add_executable(test_dmgkenlm main.cpp)
target_link_libraries(test_dmgkenlm dmgkenlm)

#add_executable(untitled main.cpp ${SRC_LIST})



