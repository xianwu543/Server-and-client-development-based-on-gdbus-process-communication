#include <iostream>
#include <gio/gio.h>
#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <chrono>
#include "../include/ITestService.h"
#include "../../Service/include/SharedMemory.h"

// export LD_LIBRARY_PATH=/home/zxw/project/Service/build:$LD_LIBRARY_PATH

/**
 * @brief 专门用于文件传输测试的客户端
 * 
 * 使用方法：./send_file_client <文件路径>
 * 例如：./send_file_client send_files/chichichi.png
 */
class SendFileClient 
{
private:
    GDBusConnection* conn;
    
public:
    SendFileClient() : conn(nullptr) {
        
        conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, nullptr);
        if (!conn) {
             std::cout << "D-Bus连接失败" << std::endl;
        } 
    }
    
    ~SendFileClient() {
        if (conn) g_object_unref(conn);
    }
    
    bool IsConnected() {
        return conn != nullptr;
    }
    
    /**
     * @brief 发送文件到服务端
     */
    bool SendFile(const std::string& file_path) {
        // 记录传输开始时间
        auto start_time = std::chrono::high_resolution_clock::now();
        std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(start_time.time_since_epoch()).count() 
                  << "] 开始传输文件: " << file_path << std::endl;
        
        if (!conn) {
            std::cout << "D-Bus未连接，无法发送文件" << std::endl;
            return false;
        }
        
        // 检查文件是否存在
        struct stat file_stat;
        if (stat(file_path.c_str(), &file_stat) != 0) {
            std::cout << "文件不存在：" << file_path << std::endl;
            return false;
        }
        
        // 获取文件信息
        FileInfo file_info = GetFileInfo(file_path);
        
        // 开始文件传输，获取会话ID和共享内存Key
        std::string session_id;
        key_t shm_key;
        if (!StartFileTransfer(file_info, session_id, shm_key)) {
            std::cout << "启动文件传输失败" << std::endl;
            return false;
        }
        
        // 初始化共享内存（Client端连接到Server创建的指定共享内存）
        SharedMemory* shared_memory = new SharedMemory(shm_key);
        if (!shared_memory->ConnectToSharedMemory()) {
            std::cout << "共享内存连接失败，文件传输功能不可用" << std::endl;
            delete shared_memory;
            return false;
        }
        
        // 发送文件数据
        bool result = SendFileData(file_path, file_info.file_size, shared_memory, session_id);
        
        // 记录结束时间并计算耗时
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        // 释放共享内存
        delete shared_memory;
        
        if (result) {
            std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(end_time.time_since_epoch()).count() 
                      << "] 传输完成: " << file_path << " | 耗时: " << duration.count() << "ms" << std::endl;
        } else {
            std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(end_time.time_since_epoch()).count() 
                      << "] 传输失败: " << file_path << std::endl;
        }
        
        return result;
    }

private:
    /**
     * @brief 获取文件信息
     */
    FileInfo GetFileInfo(const std::string& file_path) {
        FileInfo file_info;
        
        // 获取文件名（不含路径）
        size_t pos = file_path.find_last_of("/\\");
        if (pos != std::string::npos) {
            file_info.filename = file_path.substr(pos + 1);
        } else {
            file_info.filename = file_path;
        }
        
        // 获取文件信息
        struct stat file_stat;
        if (stat(file_path.c_str(), &file_stat) == 0) {
            // 获取文件大小
            file_info.file_size = file_stat.st_size;
            
            // 获取文件修改时间
            std::time_t modify_time = file_stat.st_mtime;
            std::stringstream ss;
            ss << std::put_time(std::localtime(&modify_time), "%Y-%m-%d %H:%M:%S");
            file_info.file_date = ss.str();
            
            // 计算文件MD5
            file_info.md5_hash = CalculateMD5(file_path);
        } else {
            file_info.file_size = 0;
            file_info.file_date = "Unknown";
            file_info.md5_hash = "";
        }
        
        return file_info;
    }
    
    /**
     * @brief 启动文件传输
     */
    bool StartFileTransfer(const FileInfo& file_info, std::string& session_id, key_t& shm_key) {
        // 初始化文件传输
        
        // 调用Server端的StartFileTransfer方法
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "StartFileTransfer",
            g_variant_new("((sstsi))", 
                         file_info.filename.c_str(), 
                         file_info.file_date.c_str(), 
                         file_info.file_size,
                         file_info.md5_hash.c_str(),
                         getpid()),
            nullptr,
            G_DBUS_CALL_FLAGS_NONE,
            5000,
            nullptr,
            nullptr
        );
        
        if (!result) {
            std::cout << "StartFileTransfer D-Bus调用失败" << std::endl;
            return false;
        }
        
        gboolean server_result;
        guint64 returned_shm_key;
        g_variant_get(result, "(bt)", &server_result, &returned_shm_key);
        
        if (!server_result) {
            std::cout << "Server端文件传输初始化失败" << std::endl;
            g_variant_unref(result);
            return false;
        }
        
        session_id = "client_" + std::to_string(getpid());
        shm_key = static_cast<key_t>(returned_shm_key);
        
        g_variant_unref(result);
        
        // 文件传输初始化成功
        return true;
    }
    
    /**
     * @brief 发送文件数据
     */
    bool SendFileData(const std::string& file_path, size_t file_size, SharedMemory* shared_memory, const std::string& session_id) {
        // 以二进制的方式打开文件
        std::ifstream fin(file_path, std::ios::binary);
        if (!fin.is_open()) {
            std::cout << "打开文件" << file_path << "失败。\n";
            return false;
        }
        
        size_t onread = 0;        // 每次调用fin.read()时打算读取的字节数
        size_t totalbytes = 0;    // 从文件中已读取的字节总数
        char buffer[1024];        // 存放读取数据的buffer（1KB匹配共享内存大小）
        
        size_t packet_count = 0;  // 数据包计数
        
        // 显示进度的间隔（每传输1MB显示一次进度）
        size_t progress_interval = 1024 * 1024; // 1MB
        size_t next_progress = progress_interval;
        
        while (true) {
            memset(buffer, 0, sizeof(buffer));
            
            // 计算本次应该读取的字节数，如果剩余的数据超过1024字节，就读1024字节
            if (file_size - totalbytes > 1024) {
                onread = 1024;
            } else {
                onread = file_size - totalbytes;
            }
            
            // 从文件中读取数据
            fin.read(buffer, static_cast<std::streamsize>(onread));
            
            // 写入共享内存
            if (!shared_memory->WriteData(reinterpret_cast<unsigned char*>(buffer), onread)) {
                std::cout << "写入共享内存失败" << std::endl;
                fin.close();
                return false;
            }
            
            // 通知Server接收数据包
            if (!SendFilePackage(session_id)) {
                std::cout << "发送数据包失败" << std::endl;
                fin.close();
                return false;
            }
            
            // 更新统计信息
            totalbytes += onread;
            packet_count++;
            
            // 不显示进度信息以提高传输效率
            
            // 检查是否传输完成
            if (totalbytes == file_size) break;
        }
        
        fin.close();
        return true;
    }
    
    /**
     * @brief 发送文件数据包
     */
    bool SendFilePackage(const std::string& session_id) {
        // 调用Server端的SendFilePackage方法
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SendFilePackage",
            g_variant_new("(s)", session_id.c_str()),  // 传递会话ID
            nullptr,
            G_DBUS_CALL_FLAGS_NONE,
            5000,   // 超时时间？
            nullptr,
            nullptr
        );
        
        if (!result) {
            std::cout << "SendFilePackage D-Bus调用失败" << std::endl;
            return false;
        }
        
        gboolean server_result;
        g_variant_get(result, "(b)", &server_result);
        g_variant_unref(result);
        
        return server_result ? true : false;
    }
};

int main(int argc, char* argv[]) {
    // 检查命令行参数
    if (argc != 2) {
        std::cout << "使用方法：" << argv[0] << " <文件路径>" << std::endl;
        std::cout << "例如：" << argv[0] << " send_files/chichichi.png" << std::endl;
        return 1;
    }
    
    std::string file_path = argv[1];
        
    SendFileClient client;
    
    if (!client.IsConnected()) {
        std::cout << "客户端连接失败，请确保服务端已启动" << std::endl;
        return 1;
    }
    
    // 执行文件传输
    bool result = client.SendFile(file_path);
    
    if (result) {
        std::cout << "\n文件传输测试完成！" << std::endl;
        return 0;
    } else {
        std::cout << "\n文件传输测试失败！" << std::endl;
        return 1;
    }
}
