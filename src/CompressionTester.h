#ifndef COMPRESSION_TESTER_H
#define COMPRESSION_TESTER_H

#include <vector>
#include <string>
#include <chrono>
#include <hdf5.h>

/**
 * @brief 压缩算法枚举
 */
enum class CompressionAlgorithm {
    NONE,      ///< 无压缩
    GZIP,      ///< GZIP压缩
    LZ4,       ///< LZ4压缩
    ZSTD,      ///< ZSTD压缩
    BLOSC      ///< Blosc压缩
};

/**
 * @brief 压缩测试结果结构
 */
struct CompressionResult {
    CompressionAlgorithm algorithm;  ///< 压缩算法
    int compression_level;          ///< 压缩级别
    double compression_ratio;       ///< 压缩比
    long long write_time_ms;        ///< 写入时间(毫秒)
    size_t file_size_bytes;         ///< 文件大小(字节)
    std::string algorithm_name;     ///< 算法名称
};

/**
 * @brief 压缩测试器
 * 
 * 用于测试不同HDF5压缩算法的效果
 */
class CompressionTester {
public:
    /**
     * @brief 构造函数
     * @param data 要测试的int16数据
     */
    explicit CompressionTester(const std::vector<int16_t>& data);
    
    /**
     * @brief 运行所有压缩算法测试
     * @param base_filename 基础文件名
     * @return 压缩测试结果向量
     */
    std::vector<CompressionResult> runAllTests(const std::string& base_filename);
    
    /**
     * @brief 测试特定压缩算法
     * @param algorithm 压缩算法
     * @param level 压缩级别
     * @param filename 输出文件名
     * @return 压缩测试结果
     */
    CompressionResult testCompression(CompressionAlgorithm algorithm, int level, const std::string& filename);
    
    /**
     * @brief 获取算法名称
     * @param algorithm 压缩算法
     * @return 算法名称字符串
     */
    std::string getAlgorithmName(CompressionAlgorithm algorithm);

private:
    std::vector<int16_t> data_;
    
    /**
     * @brief 创建HDF5文件属性列表
     * @param algorithm 压缩算法
     * @param level 压缩级别
     * @return 属性列表ID
     */
    hid_t createPropertyList(CompressionAlgorithm algorithm, int level);
    
    /**
     * @brief 写入HDF5文件
     * @param filename 文件名
     * @param prop_id 属性列表ID
     * @return 写入时间(毫秒)
     */
    long long writeFile(const std::string& filename, hid_t prop_id);
    
    /**
     * @brief 获取文件大小
     * @param filename 文件名
     * @return 文件大小(字节)
     */
    size_t getFileSize(const std::string& filename);
};

#endif // COMPRESSION_TESTER_H