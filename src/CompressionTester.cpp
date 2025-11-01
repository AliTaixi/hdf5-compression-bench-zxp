#include "CompressionTester.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <stdexcept>

namespace fs = std::filesystem;

CompressionTester::CompressionTester(const std::vector<int16_t>& data) 
    : data_(data) {
}

std::vector<CompressionResult> CompressionTester::runAllTests(const std::string& base_filename) {
    std::vector<CompressionResult> results;
    
    // 测试无压缩
    {
        std::string filename = base_filename + "_none.hdf5";
        CompressionResult result = testCompression(CompressionAlgorithm::NONE, 0, filename);
        results.push_back(result);
    }
    
    // 测试GZIP压缩 (不同级别)
    for (int level = 1; level <= 9; level += 3) {
        std::string filename = base_filename + "_gzip_" + std::to_string(level) + ".hdf5";
        CompressionResult result = testCompression(CompressionAlgorithm::GZIP, level, filename);
        results.push_back(result);
    }
    
    // 测试LZ4压缩
    {
        std::string filename = base_filename + "_lz4_2.hdf5";
        CompressionResult result = testCompression(CompressionAlgorithm::LZ4, 2, filename);
        results.push_back(result);
    }
    
    // 测试ZSTD压缩 (不同级别)
    for (int level : {1, 5, 10, 15, 20}) {
        if (level <= 22) {  // ZSTD最大级别是22
            std::string filename = base_filename + "_zstd_" + std::to_string(level) + ".hdf5";
            CompressionResult result = testCompression(CompressionAlgorithm::ZSTD, level, filename);
            results.push_back(result);
        }
    }
    
    // 测试Blosc压缩 (如果可用)
    // 注意: Blosc可能需要额外的配置
    /*
    {
        std::string filename = base_filename + "_blosc_3.hdf5";
        CompressionResult result = testCompression(CompressionAlgorithm::BLOSC, 3, filename);
        results.push_back(result);
    }
    */
    
    return results;
}

CompressionResult CompressionTester::testCompression(CompressionAlgorithm algorithm, int level, const std::string& filename) {
    CompressionResult result;
    result.algorithm = algorithm;
    result.compression_level = level;
    result.algorithm_name = getAlgorithmName(algorithm);
    
    // 创建属性列表
    hid_t prop_id = createPropertyList(algorithm, level);
    if (prop_id < 0) {
        throw std::runtime_error("无法创建属性列表");
    }
    
    // 写入文件并测量时间
    auto start_time = std::chrono::high_resolution_clock::now();
    long long write_time_ms = writeFile(filename, prop_id);
    auto end_time = std::chrono::high_resolution_clock::now();
    
    result.write_time_ms = write_time_ms;
    
    // 获取文件大小
    result.file_size_bytes = getFileSize(filename);
    
    // 计算压缩比 (需要基准文件大小)
    // 基准文件大小应该通过写入未压缩版本获得
    // 这里暂时设为1，实际应在主程序中设置正确的基准值
    result.compression_ratio = 1.0;
    
    // 清理属性列表
    H5Pclose(prop_id);
    
    return result;
}

hid_t CompressionTester::createPropertyList(CompressionAlgorithm algorithm, int level) {
    // 创建属性列表
    hid_t prop_id = H5Pcreate(H5P_DATASET_CREATE);
    if (prop_id < 0) {
        return -1;
    }
    
    // 设置数据块大小
    hsize_t chunk_dims[1] = {1024};
    herr_t status = H5Pset_chunk(prop_id, 1, chunk_dims);
    if (status < 0) {
        H5Pclose(prop_id);
        return -1;
    }
    
    // 根据算法设置压缩
    switch (algorithm) {
        case CompressionAlgorithm::NONE:
            // 无压缩，不需要额外设置
            break;
            
        case CompressionAlgorithm::GZIP:
            status = H5Pset_deflate(prop_id, level);
            if (status < 0) {
                H5Pclose(prop_id);
                return -1;
            }
            break;
            
        case CompressionAlgorithm::LZ4:
            // 注意: LZ4支持可能需要HDF5 1.10+和相应的过滤器
            // 这里使用shuffle过滤器配合LZ4
            H5Pset_shuffle(prop_id);
            // H5Pset_filter(prop_id, H5Z_FILTER_LZ4, H5Z_FLAG_OPTIONAL, 0, nullptr);
            break;
            
        case CompressionAlgorithm::ZSTD:
            // 注意: ZSTD支持可能需要HDF5 1.10+和相应的过滤器
            // H5Pset_filter(prop_id, H5Z_FILTER_ZSTD, H5Z_FLAG_OPTIONAL, 1, &level);
            break;
            
        case CompressionAlgorithm::BLOSC:
            // Blosc需要特殊的配置
            // 暂时不启用
            break;
    }
    
    return prop_id;
}

long long CompressionTester::writeFile(const std::string& filename, hid_t prop_id) {
    // 创建文件
    hid_t file_id = H5Fcreate(filename.c_str(), H5F_ACC_TRUNC, H5P_DEFAULT, H5P_DEFAULT);
    if (file_id < 0) {
        throw std::runtime_error("无法创建HDF5文件: " + filename);
    }
    
    // 创建数据空间
    hsize_t dims[1] = {data_.size()};
    hid_t dataspace_id = H5Screate_simple(1, dims, nullptr);
    if (dataspace_id < 0) {
        H5Fclose(file_id);
        throw std::runtime_error("无法创建数据空间");
    }
    
    // 创建数据集
    hid_t dataset_id = H5Dcreate2(file_id, "signal_data", H5T_NATIVE_SHORT, dataspace_id, 
                                  H5P_DEFAULT, prop_id, H5P_DEFAULT);
    if (dataset_id < 0) {
        H5Sclose(dataspace_id);
        H5Fclose(file_id);
        throw std::runtime_error("无法创建数据集");
    }
    
    // 开始计时
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // 写入数据
    herr_t status = H5Dwrite(dataset_id, H5T_NATIVE_SHORT, H5S_ALL, H5S_ALL, H5P_DEFAULT, data_.data());
    if (status < 0) {
        H5Dclose(dataset_id);
        H5Sclose(dataspace_id);
        H5Fclose(file_id);
        throw std::runtime_error("写入数据失败");
    }
    
    // 结束计时
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    // 清理资源
    H5Dclose(dataset_id);
    H5Sclose(dataspace_id);
    H5Fclose(file_id);
    
    return duration.count();
}

size_t CompressionTester::getFileSize(const std::string& filename) {
    try {
        return fs::file_size(filename);
    } catch (const fs::filesystem_error& ex) {
        return 0;
    }
}

std::string CompressionTester::getAlgorithmName(CompressionAlgorithm algorithm) {
    switch (algorithm) {
        case CompressionAlgorithm::NONE:  return "None";
        case CompressionAlgorithm::GZIP:  return "GZIP";
        case CompressionAlgorithm::LZ4:   return "LZ4";
        case CompressionAlgorithm::ZSTD:  return "ZSTD";
        case CompressionAlgorithm::BLOSC: return "Blosc";
        default: return "Unknown";
    }
}