# 启用测试
find_package(GTest REQUIRED)

# 创建测试可执行文件
add_executable(hdf5_compression_tests
    HDF5ReaderTest.cpp
    CompressionTesterTest.cpp
    main_test.cpp
    ../src/CompressionTester.cpp
)

# 链接必要的库
target_link_libraries(hdf5_compression_tests 
    GTest::gtest 
    GTest::gtest_main
    ${HDF5_LIBRARIES}
)

# 添加包含目录
target_include_directories(hdf5_compression_tests PRIVATE 
    ${CMAKE_SOURCE_DIR}/src
)

# 注册测试
add_test(NAME HDF5CompressionTests COMMAND hdf5_compression_tests)