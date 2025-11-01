#ifndef BENCHMARK_RUNNER_H
#define BENCHMARK_RUNNER_H

#include "HDF5Reader.h"
#include "CompressionTester.h"
#include <string>
#include <vector>

/**
 * @brief 基准测试运行器
 * 
 * 协调整个HDF5压缩测试过程
 */
class BenchmarkRunner {
public:
    /**
     * @brief 构造函数
     * @param input_filename 输入HDF5文件名
     */
    explicit BenchmarkRunner(const std::string& input_filename);
    
    /**
     * @brief 运行完整测试
     * @param output_base_filename 输出文件基础名称
     */
    void runBenchmark(const std::string& output_base_filename);
    
    /**
     * @brief 生成测试报告
     * @param results 测试结果
     * @param report_filename 报告文件名
     */
    void generateReport(const std::vector<CompressionResult>& results, const std::string& report_filename);

private:
    std::string input_filename_;
    double baseline_size_;  // 基准文件大小（未压缩）
    
    /**
     * @brief 获取基准文件大小
     * @param filename 文件名
     * @return 基准大小
     */
    double getBaselineSize(const std::string& filename);
};

#endif // BENCHMARK_RUNNER_H