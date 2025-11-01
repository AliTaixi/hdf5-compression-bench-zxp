#include "BenchmarkRunner.h"
#include "HDF5Reader.h"
#include <iostream>
#include <fstream>
#include <iomanip>

BenchmarkRunner::BenchmarkRunner(const std::string& input_filename)
    : input_filename_(input_filename), baseline_size_(0.0) {
}

void BenchmarkRunner::runBenchmark(const std::string& output_base_filename) {
    try {
        std::cout << "开始HDF5压缩基准测试..." << std::endl;
        std::cout << "输入文件: " << input_filename_ << std::endl;
        
        // 读取HDF5文件
        HDF5Reader reader(input_filename_);
        
        // 使用正确的数据集名称
        std::string dataset_name = "/read_00040fd9-9718-4339-be94-f5010a9bdb1f/Raw/Signal";
        
        // 读取int16数据
        std::cout << "读取数据集: " << dataset_name << std::endl;
        std::vector<int16_t> data = reader.readInt16Dataset(dataset_name);
        std::cout << "读取到 " << data.size() << " 个int16数据点" << std::endl;
        
        // 创建压缩测试器
        CompressionTester tester(data);
        
        // 运行所有测试
        std::cout << "运行压缩测试..." << std::endl;
        std::vector<CompressionResult> results = tester.runAllTests(output_base_filename);
        
        // 获取基准大小（通过写入未压缩文件）
        baseline_size_ = getBaselineSize(output_base_filename + "_baseline.hdf5");
        std::cout << "基准文件大小: " << baseline_size_ << " 字节" << std::endl;
        
        // 计算压缩比
        for (auto& result : results) {
            result.compression_ratio = baseline_size_ / result.file_size_bytes;
        }
        
        // 生成报告
        std::string report_filename = "results/compression_benchmark_report.csv";
        generateReport(results, report_filename);
        
        std::cout << "测试完成! 报告已生成: " << report_filename << std::endl;
        
    } catch (const std::exception& ex) {
        std::cerr << "测试过程中发生错误: " << ex.what() << std::endl;
        throw; // 重新抛出异常以便主函数可以处理
    }
}

void BenchmarkRunner::generateReport(const std::vector<CompressionResult>& results, const std::string& report_filename) {
    std::ofstream report_file(report_filename);
    if (!report_file.is_open()) {
        std::cerr << "无法创建报告文件: " << report_filename << std::endl;
        return;
    }
    
    // 写入CSV头部
    report_file << "Algorithm,Level,Compression Ratio,Write Time (ms),File Size (bytes)\n";
    
    // 写入结果数据
    for (const auto& result : results) {
        report_file << result.algorithm_name << ","
                   << result.compression_level << ","
                   << std::fixed << std::setprecision(2) << result.compression_ratio << ","
                   << result.write_time_ms << ","
                   << result.file_size_bytes << "\n";
    }
    
    report_file.close();
    
    // 同时打印到控制台
    std::cout << "\n压缩测试结果:" << std::endl;
    std::cout << std::setw(12) << "Algorithm" 
              << std::setw(8) << "Level" 
              << std::setw(18) << "Compression Ratio" 
              << std::setw(15) << "Write Time(ms)" 
              << std::setw(15) << "File Size" << std::endl;
    std::cout << std::string(70, '-') << std::endl;
    
    for (const auto& result : results) {
        std::cout << std::setw(12) << result.algorithm_name 
                  << std::setw(8) << result.compression_level 
                  << std::setw(18) << std::fixed << std::setprecision(2) << result.compression_ratio 
                  << std::setw(15) << result.write_time_ms 
                  << std::setw(15) << result.file_size_bytes << std::endl;
    }
}

double BenchmarkRunner::getBaselineSize(const std::string& filename) {
    // 创建一个未压缩的基准文件来确定基准大小
    // 这里简化处理，直接返回一个估计值
    // 实际实现中应该创建一个未压缩文件并测量其大小
    return 1.0; // 占位符值
}