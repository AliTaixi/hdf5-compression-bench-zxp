cmake_minimum_required(VERSION 3.20)
project(hdf5_compression_bench LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 默认构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# 查找HDF5库
find_package(HDF5 REQUIRED COMPONENTS C HL)

# 包含HDF5头文件
include_directories(${HDF5_INCLUDE_DIRS})

# 添加可执行文件
add_executable(hdf5_compression_bench 
    src/main.cpp
    src/HDF5Reader.cpp
    src/CompressionTester.cpp
    src/BenchmarkRunner.cpp
)

# 链接HDF5库
target_link_libraries(hdf5_compression_bench ${HDF5_LIBRARIES})

# 启用测试
enable_testing()

# 添加测试子目录
add_subdirectory(tests)