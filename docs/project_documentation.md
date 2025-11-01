# HDF5 Compression Benchmark 项目文档

## 项目概述

本项目旨在评估不同HDF5压缩算法对int16信号数据的压缩效果。通过读取现有的HDF5文件，将其数据重新保存为不同压缩格式，并比较它们的压缩比和写入性能。

## 项目结构

```
hdf5-compression-bench/
├── CMakeLists.txt           # 主CMake构建配置
├── vcpkg.json              # vcpkg依赖配置
├── .gitignore              # Git忽略文件
├── src/                    # 源代码目录
│   ├── main.cpp            # 主程序入口
│   ├── HDF5Reader.h/cpp    # HDF5文件读取器
│   ├── CompressionTester.h/cpp # 压缩测试器
│   └── BenchmarkRunner.h/cpp   # 基准测试运行器
├── tests/                  # 测试代码目录
│   ├── CMakeLists.txt      # 测试构建配置
│   ├── main_test.cpp       # 测试主程序
│   ├── HDF5ReaderTest.cpp  # HDF5读取器测试
│   └── CompressionTesterTest.cpp # 压缩测试器测试
├── docs/                   # 文档目录
├── scripts/                # 脚本目录
├── python/                 # Python辅助脚本（可选）
├── data/                   # 测试数据目录
└── results/                # 测试结果目录
```

## 构建说明

### 环境要求

- C++17兼容的编译器
- CMake 3.20+
- vcpkg包管理器（推荐）
- HDF5库
- GoogleTest库

### 使用vcpkg安装依赖

```bash
# 克隆vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh  # Linux/macOS
# 或
./bootstrap-vcpkg.bat # Windows

# 安装依赖
./vcpkg install hdf5 gtest
```

### 构建项目

```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg根目录]/scripts/buildsystems/vcpkg.cmake
make -j$(nproc)
```

## 使用说明

构建完成后，运行可执行文件：

```bash
./hdf5_compression_bench PBG08621_pass_6c7986d6_167483a9_0.hdf5 test_run
```

这将生成一系列测试文件和一个CSV格式的测试报告，位于[results](file:///d%3A/vscode_space/hdf5-compression-bench/results)目录中。

## 测试说明

项目使用GoogleTest框架进行单元测试。可以通过以下方式运行测试：

```bash
cd build
ctest --verbose
```

或直接运行测试可执行文件：

```bash
./tests/hdf5_compression_tests
```

## 类设计说明

### HDF5Reader类

负责读取HDF5文件中的int16信号数据。

主要功能：
- 打开和关闭HDF5文件
- 读取指定的数据集
- 获取文件中的所有数据集名称

### CompressionTester类

负责测试不同压缩算法的效果。

主要功能：
- 支持多种压缩算法（NONE, GZIP, LZ4, ZSTD等）
- 测量写入时间和文件大小
- 计算压缩比

### BenchmarkRunner类

协调整个测试过程。

主要功能：
- 组织测试流程
- 生成测试报告
- 计算基准文件大小

## 支持的压缩算法

1. **NONE** - 无压缩（基准）
2. **GZIP** - GZIP压缩（级别1-9）
3. **LZ4** - LZ4压缩（快速压缩）
4. **ZSTD** - ZSTD压缩（平衡压缩速度和比率）
5. **BLOSC** - Blosc压缩（高级压缩选项）

## 输出结果

测试结果将以CSV格式保存在[results/compression_benchmark_report.csv](file:///d%3A/vscode_space/hdf5-compression-bench/results/compression_benchmark_report.csv)文件中，包含以下字段：

- Algorithm: 压缩算法名称
- Level: 压缩级别
- Compression Ratio: 压缩比（相对于未压缩文件）
- Write Time (ms): 写入时间（毫秒）
- File Size (bytes): 文件大小（字节）

## 扩展性

项目设计具有良好的扩展性，可以轻松添加新的压缩算法或修改测试参数。