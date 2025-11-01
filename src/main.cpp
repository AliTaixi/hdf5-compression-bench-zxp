#include "BenchmarkRunner.h"
#include <iostream>
#include <string>

/**
 * @brief HDF5压缩算法测试主程序
 * 
 * 该程序用于测试不同HDF5压缩算法对int16信号数据的压缩效果
 */
int main(int argc, char* argv[]) {
    std::cout << "HDF5 Compression Benchmark Tool" << std::endl;
    std::cout << "===============================" << std::endl;
    
    // 检查命令行参数
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <input_hdf5_file> [output_base_name]" << std::endl;
        std::cout << "示例: " << argv[0] << " PBG08621_pass_6c7986d6_167483a9_0.hdf5 test_output" << std::endl;
        return 1;
    }
    
    std::string input_filename = argv[1];
    std::string output_base_name = "output";
    
    if (argc >= 3) {
        output_base_name = argv[2];
    }
    
    try {
        // 创建基准测试运行器并运行测试
        BenchmarkRunner runner(input_filename);
        runner.runBenchmark(output_base_name);
        
        std::cout << "\n测试完成!" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "程序执行出错: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}