#include <gtest/gtest.h>
#include "../src/HDF5Reader.h"
#include <stdexcept>

/**
 * @brief HDF5Reader类的单元测试
 */
class HDF5ReaderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 在每个测试前执行的设置代码
    }

    void TearDown() override {
        // 在每个测试后执行的清理代码
    }
};

// 测试构造函数和析构函数
TEST_F(HDF5ReaderTest, ConstructorAndDestructor) {
    // 注意：此测试需要一个有效的HDF5文件
    // 由于我们没有测试文件，这里只是演示测试结构
    // ASSERT_THROW(HDF5Reader reader("nonexistent_file.hdf5"), std::runtime_error);
}

// 测试读取int16数据集
TEST_F(HDF5ReaderTest, ReadInt16Dataset) {
    // 此测试同样需要一个有效的HDF5文件
    // 实际测试中需要提供测试数据
}