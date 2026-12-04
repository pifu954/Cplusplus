cmake_minimum_required(VERSION 3.16)
project(ConcurrentMemoryPool LANGUAGES CXX)

# ------------------------------------------------------------------ 全局设置
# 单配置生成器（Ninja / Makefile）下如果不指定，默认构建类型是空的 → 没有优化。
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT CMAKE_CONFIGURATION_TYPES)
  message(WARNING "当前是 Debug 构建(-O0)：bench 的数字没有意义。请用 -DCMAKE_BUILD_TYPE=RelWithDebInfo 重新配置。")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 源码目录：默认就是本文件所在目录（与现有 VS 工程一致，文件都在根目录平铺）
set(MP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

# ------------------------------------------------------------------ 选项
option(MP_UTF8_SOURCES
  "源码已从 GBK 转成 UTF-8（12.20 上 Linux 前必须打开，见 PORTING_LINUX.md）" OFF)

set(MP_SANITIZE "" CACHE STRING "空 / address / thread（thread 仅 Linux + GCC/Clang）")

# ------------------------------------------------------------------ 编译选项
if(MSVC)
  add_compile_options(/W4 /permissive- /Zc:__cplusplus)
  # 编码：老文件（Common.h / *.cpp / test.cpp）是 GBK，系统代码页 936 下能直接编。
  # 新文件（bench/ 下）是 UTF-8，必须单独加 /utf-8，否则 MSVC 会按 GBK 误读
  # 中文注释、把后面的行吞掉，报一堆莫名其妙的语法错误。
  # 全部转成 UTF-8 之后打开 -DMP_UTF8_SOURCES=ON 即可全局生效。
  if(MP_UTF8_SOURCES)
    add_compile_options(/utf-8)
  endif()
  # MSVC 没有 -pthread、没有 TSan；ASan 需要 VS2019 16.9+
  if(MP_SANITIZE STREQUAL "address")
    add_compile_options(/fsanitize=address)
    add_link_options(/fsanitize=address)
  elseif(MP_SANITIZE STREQUAL "thread")
    message(FATAL_ERROR "MSVC 不支持 ThreadSanitizer，请到 Linux 上用 GCC/Clang 打开 -DMP_SANITIZE=thread")
  endif()
else()
  add_compile_options(-Wall -Wextra -Wpedantic -pthread)
  if(MP_SANITIZE STREQUAL "address")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
  elseif(MP_SANITIZE STREQUAL "thread")
    add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
    add_link_options(-fsanitize=thread)
  endif()
endif()

# ------------------------------------------------------------------ 目标
# 三个 .cpp 就是库的全部实现；ConcurrentAlloc.h 是纯头文件，被使用方直接 include。
add_library(mempool STATIC
  "${MP_ROOT}/CentralCache.cpp"
  "${MP_ROOT}/PageCache.cpp"
  "${MP_ROOT}/ThreadCache.cpp"
)
target_include_directories(mempool PUBLIC "${MP_ROOT}")
if(NOT MSVC)
  target_link_libraries(mempool PUBLIC pthread)
endif()

add_executable(bench bench/latency_bench.cpp)
target_link_libraries(bench PRIVATE mempool)
if(MSVC AND NOT MP_UTF8_SOURCES)
  target_compile_options(bench PRIVATE /utf-8)   # 见上面关于编码的说明
endif()
if(WIN32)
  target_link_libraries(bench PRIVATE psapi)
endif()

# ---------------------------------------------------------------- 测试
enable_testing()

# 缺陷 1：页号映射只覆盖 4GB，x64 上越界写
add_executable(test_pagemap tests/test_pagemap.cpp)
target_link_libraries(test_pagemap PRIVATE mempool)
if(MSVC AND NOT MP_UTF8_SOURCES)
  target_compile_options(test_pagemap PRIVATE /utf-8)
endif()
add_test(NAME pagemap COMMAND test_pagemap)

# 缺陷 2：大块 span 未置 _isUse，释放时被合并吞掉相邻活对象
add_executable(test_bigspan tests/test_bigspan.cpp)
target_link_libraries(test_bigspan PRIVATE mempool)
if(MSVC AND NOT MP_UTF8_SOURCES)
  target_compile_options(test_bigspan PRIVATE /utf-8)
endif()
add_test(NAME bigspan COMMAND test_bigspan)

message(STATUS "MP_ROOT        = ${MP_ROOT}")
message(STATUS "MP_SANITIZE    = '${MP_SANITIZE}'")
message(STATUS "MP_UTF8_SOURCES= ${MP_UTF8_SOURCES}")
message(STATUS "CMAKE_BUILD_TYPE = ${CMAKE_BUILD_TYPE}")
