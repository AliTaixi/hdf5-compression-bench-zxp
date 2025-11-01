#ifndef HDF5_READER_H
#define HDF5_READER_H

#include <vector>
#include <string>
#include <hdf5.h>

/**
 * @brief HDF5文件读取器
 * 
 * 用于读取HDF5文件中的int16信号数据
 */
class HDF5Reader {
public:
    /**
     * @brief 构造函数
     * @param filename HDF5文件路径
     */
    explicit HDF5Reader(const std::string& filename);
    
    /**
     * @brief 析构函数
     */
    ~HDF5Reader();
    
    /**
     * @brief 读取int16数据
     * @param dataset_name 数据集名称
     * @return 包含int16数据的向量
     */
    std::vector<int16_t> readInt16Dataset(const std::string& dataset_name);
    
    /**
     * @brief 获取所有数据集名称
     * @return 数据集名称列表
     */
    std::vector<std::string> getAllDatasetNames();

private:
    std::string filename_;
    hid_t file_id_;
    bool is_open_;
};

#endif // HDF5_READER_H