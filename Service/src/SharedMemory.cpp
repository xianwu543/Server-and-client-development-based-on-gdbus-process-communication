#include "SharedMemory.h"
#include <iostream>
#include <errno.h>

SharedMemory::SharedMemory() 
    : shm_id(-1), shared_buffer(nullptr), is_creator(false), current_key(BASE_SHM_KEY) {
}

SharedMemory::SharedMemory(key_t custom_key) 
    : shm_id(-1), shared_buffer(nullptr), is_creator(false), current_key(custom_key) {
}

SharedMemory::~SharedMemory() {
    Cleanup();
}

key_t SharedMemory::GenerateUniqueKey() {
    // 使用当前时间戳和随机数生成唯一Key
    auto now = std::chrono::high_resolution_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 9999);
    
    // 组合时间戳和随机数，确保在BASE_SHM_KEY范围内
    key_t unique_key = BASE_SHM_KEY + (timestamp % 1000) * 10000 + dis(gen);
    
    std::cout << "生成唯一共享内存Key: 0x" << std::hex << unique_key << std::dec << std::endl;
    return unique_key;
}

bool SharedMemory::CreateSharedMemory() {
    return CreateSharedMemory(current_key);
}

bool SharedMemory::CreateSharedMemory(key_t custom_key) {
    current_key = custom_key;
    
    // 创建共享内存段
    shm_id = shmget(current_key, sizeof(FileBuffer), IPC_CREAT | 0666);
    if (shm_id == -1) {
        std::cout << "创建共享内存失败 (Key: 0x" << std::hex << current_key << std::dec << "): " << strerror(errno) << std::endl;
        return false;
    }
    
    // 将共享内存段附加到进程地址空间
    shared_buffer = static_cast<FileBuffer*>(shmat(shm_id, nullptr, 0));
    if (shared_buffer == (void*)-1) {
        std::cout << "附加共享内存失败: " << strerror(errno) << std::endl;
        // 创建失败，删除共享内存段
        shmctl(shm_id, IPC_RMID, nullptr);
        return false;
    }
    
    // 初始化缓冲区
    shared_buffer->data_size = 0;
    memset(shared_buffer->data, 0, BUFFER_SIZE);
    
    is_creator = true;
    std::cout << "共享内存创建成功，Key: 0x" << std::hex << current_key << std::dec << ", ID: " << shm_id << std::endl;
    return true;
}

bool SharedMemory::ConnectToSharedMemory() {
    return ConnectToSharedMemory(current_key);
}

bool SharedMemory::ConnectToSharedMemory(key_t custom_key) {
    current_key = custom_key;
    
    // 获取已存在的共享内存段
    shm_id = shmget(current_key, sizeof(FileBuffer), 0666);
    if (shm_id == -1) {
        std::cout << "获取共享内存失败 (Key: 0x" << std::hex << current_key << std::dec << "): " << strerror(errno) << std::endl;
        return false;
    }
    
    // 将共享内存段附加到进程地址空间
    shared_buffer = static_cast<FileBuffer*>(shmat(shm_id, nullptr, 0));
    if (shared_buffer == (void*)-1) {
        std::cout << "附加共享内存失败: " << strerror(errno) << std::endl;
        return false;
    }
    
    is_creator = false;
    std::cout << "共享内存连接成功，Key: 0x" << std::hex << current_key << std::dec << ", shm_id: " << shm_id << std::endl;
    return true;
}

bool SharedMemory::WriteData(const unsigned char* data, size_t size) {
    if (!shared_buffer || shared_buffer == (void*)-1) {
        std::cout << "共享内存未初始化" << std::endl;
        return false;
    }
    
    if (size > BUFFER_SIZE) {
        std::cout << "数据大小超过缓冲区限制: " << size << " > " << BUFFER_SIZE << std::endl;
        return false;
    }
    
    // 写入数据到共享内存
    shared_buffer->data_size = size;
    memcpy(shared_buffer->data, data, size);
    
    // std::cout << "写入数据到共享内存: " << size << " 字节" << std::endl;
    return true;
}

bool SharedMemory::ReadData(unsigned char* buffer, size_t& size) {
    if (!shared_buffer || shared_buffer == (void*)-1) {
        std::cout << "共享内存未初始化" << std::endl;
        return false;
    }
    
    size = shared_buffer->data_size;
    if (size > 0) {
        memcpy(buffer, shared_buffer->data, size);
        // std::cout << "从共享内存读取数据: " << size << " 字节" << std::endl;
        
        // 清空缓冲区标记（但保留数据供调试）
        shared_buffer->data_size = 0;
        return true;
    }
    
    return false;
}

void SharedMemory::Cleanup() {
    // 分离共享内存段
    if (shared_buffer && shared_buffer != (void*)-1) {
        if (shmdt(shared_buffer) == -1) {
            std::cout << "分离共享内存失败: " << strerror(errno) << std::endl;
        }
        shared_buffer = nullptr;
    }
    
    // 如果是创建者，删除共享内存段
    if (is_creator && shm_id != -1) {
        if (shmctl(shm_id, IPC_RMID, nullptr) == -1) {
            std::cout << "删除共享内存失败: " << strerror(errno) << std::endl;
        } else {
            std::cout << "共享内存已清理，Key: 0x" << std::hex << current_key << std::dec << ", ID: " << shm_id << std::endl;
        }
    }
    
    shm_id = -1;
}

// MD5计算函数实现
std::string CalculateMD5(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary);
    if (!file.is_open()) return "";
    
    MD5_CTX md5_ctx;
    MD5_Init(&md5_ctx);
    
    char buffer[1024];
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        MD5_Update(&md5_ctx, buffer, file.gcount());
    }
    file.close();
    
    unsigned char result[MD5_DIGEST_LENGTH];
    MD5_Final(result, &md5_ctx);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
        ss << std::setw(2) << static_cast<unsigned>(result[i]);
    }
    return ss.str();
}