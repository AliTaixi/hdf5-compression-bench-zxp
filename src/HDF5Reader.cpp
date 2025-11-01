#include "HDF5Reader.h"
#include <iostream>
#include <stdexcept>

HDF5Reader::HDF5Reader(const std::string& filename) 
    : filename_(filename), is_open_(false) {
    // 打开HDF5文件
    file_id_ = H5Fopen(filename.c_str(), H5F_ACC_RDONLY, H5P_DEFAULT);
    if (file_id_ < 0) {
        throw std::runtime_error("无法打开HDF5文件: " + filename);
    }
    is_open_ = true;
}

HDF5Reader::~HDF5Reader() {
    if (is_open_ && file_id_ >= 0) {
        H5Fclose(file_id_);
    }
}

std::vector<int16_t> HDF5Reader::readInt16Dataset(const std::string& dataset_name) {
    if (!is_open_) {
        throw std::runtime_error("HDF5文件未打开");
    }
    
    // 打开数据集
    hid_t dataset_id = H5Dopen(file_id_, dataset_name.c_str(), H5P_DEFAULT);
    if (dataset_id < 0) {
        throw std::runtime_error("无法打开数据集: " + dataset_name + "。可能是数据集不存在或需要特定的过滤器插件（如VBZ）");
    }
    
    // 获取数据空间
    hid_t dataspace_id = H5Dget_space(dataset_id);
    if (dataspace_id < 0) {
        H5Dclose(dataset_id);
        throw std::runtime_error("无法获取数据空间");
    }
    
    // 获取数据维度
    hsize_t dims[2];
    int ndims = H5Sget_simple_extent_dims(dataspace_id, dims, nullptr);
    
    // 计算元素总数
    hsize_t total_elements = 1;
    for (int i = 0; i < ndims; i++) {
        total_elements *= dims[i];
    }
    
    // 创建结果向量
    std::vector<int16_t> data(total_elements);
    
    // 读取数据
    herr_t status = H5Dread(dataset_id, H5T_NATIVE_SHORT, H5S_ALL, H5S_ALL, H5P_DEFAULT, data.data());
    if (status < 0) {
        H5Sclose(dataspace_id);
        H5Dclose(dataset_id);
        throw std::runtime_error("读取数据失败。数据可能使用了需要特定插件（如VBZ）的压缩方式");
    }
    
    // 清理资源
    H5Sclose(dataspace_id);
    H5Dclose(dataset_id);
    
    return data;
}

std::vector<std::string> HDF5Reader::getAllDatasetNames() {
    // TODO: 实现获取所有数据集名称的功能
    std::vector<std::string> names;
    // 这里需要实现递归遍历HDF5文件结构的逻辑
    return names;
}