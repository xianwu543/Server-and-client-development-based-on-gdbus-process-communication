#pragma once
#include <string>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstring>
#include <random>
#include <chrono>
#include <openssl/md5.h>
#include <fstream>
#include <iomanip>
#include <sstream>

/**
 * @brief 共享内存管理类
 * 用于Client和Server之间的文件数据传输
 * 支持多个客户端并发文件传输，每个会话使用独立的共享内存
 */
class SharedMemory {
public:
    static const size_t BUFFER_SIZE = 1024;  // 1KB缓冲区
    static const key_t BASE_SHM_KEY = 0x5000; // 共享内存基础Key
    
    struct FileBuffer {
        size_t data_size;                    // 当前数据块大小
        unsigned char data[BUFFER_SIZE];     // 数据缓冲区
    };

    SharedMemory();
    SharedMemory(key_t custom_key);  // 使用指定Key的构造函数
    ~SharedMemory();

    // 生成唯一的共享内存Key
    static key_t GenerateUniqueKey();
    
    // 创建共享内存（Server端使用）
    bool CreateSharedMemory();
    bool CreateSharedMemory(key_t custom_key);
    
    // 连接到共享内存（Client端使用）
    bool ConnectToSharedMemory();
    bool ConnectToSharedMemory(key_t custom_key);
    
    // 写入数据到共享内存（Client端使用）
    bool WriteData(const unsigned char* data, size_t size);
    
    // 从共享内存读取数据（Server端使用）
    bool ReadData(unsigned char* buffer, size_t& size);
    
    // 获取当前使用的Key
    key_t GetCurrentKey() const { return current_key; }
    
    // 清理共享内存
    void Cleanup();

private:
    int shm_id;                             // 共享内存ID
    FileBuffer* shared_buffer;              // 共享内存指针
    bool is_creator;                        // 是否是创建者
    key_t current_key;                      // 当前使用的共享内存Key
};

/**
 * @brief 计算文件的MD5值
 * @param file_path 文件路径
 * @return MD5字符串，计算失败返回空字符串
 */
std::string CalculateMD5(const std::string& file_path);