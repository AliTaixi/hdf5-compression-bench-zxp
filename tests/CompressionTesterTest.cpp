#include <gtest/gtest.h>
#include "../src/CompressionTester.h"
#include <vector>

/**
 * @brief CompressionTester类的单元测试
 */
class CompressionTesterTest : public ::testing::Test {
protected:
    std::vector<int16_t> test_data_;

    void SetUp() override {
        // 创建一些测试数据
        test_data_ = {1, 2, 3, 4, 5, 100, 200, 300, 400, 500};
        for (int i = 0; i < 1000; i++) {
            test_data_.push_back(static_cast<int16_t>(i % 32768));
        }
    }

    void TearDown() override {
        // 清理代码
    }
};

// 测试构造函数
TEST_F(CompressionTesterTest, Constructor) {
    CompressionTester tester(test_data_);
    // 构造函数不应该抛出异常
    SUCCEED();
}

// 测试获取算法名称
TEST_F(CompressionTesterTest, GetAlgorithmName) {
    CompressionTester tester(test_data_);
    
    EXPECT_EQ(tester.getAlgorithmName(CompressionAlgorithm::NONE), "None");
    EXPECT_EQ(tester.getAlgorithmName(CompressionAlgorithm::GZIP), "GZIP");
    EXPECT_EQ(tester.getAlgorithmName(CompressionAlgorithm::LZ4), "LZ4");
    EXPECT_EQ(tester.getAlgorithmName(CompressionAlgorithm::ZSTD), "ZSTD");
    EXPECT_EQ(tester.getAlgorithmName(CompressionAlgorithm::BLOSC), "Blosc");
}