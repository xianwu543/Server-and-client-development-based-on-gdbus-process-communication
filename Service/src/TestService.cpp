#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <map>
#include <chrono>
#include "../include/ITestService.h"
#include "../include/ITestListener.h"
#include "../include/DBusService.h"
#include "../include/SharedMemory.h"
#include "../include/ConfigManager.h"

class TestService : public ITestService 
{
private:
    TestInfo test_info_value;  // 所有数据都保存在TestInfo结构体中
    DBusService* dbus_service; // D-Bus通信服务
    ConfigManager* config_manager; // 配置管理器
    
    // 文件传输会话管理
    struct FileTransferSession {
        SharedMemory* shared_memory;     // 专用共享内存
        std::ofstream file_stream;       // 文件流
        std::string filename;            // 文件名
        size_t expected_size;            // 期望的文件大小
        size_t received_bytes;           // 已接收的字节数
        key_t shm_key;                   // 共享内存Key
        std::string client_id;           // 客户端标识
        std::string original_md5;        // 原始文件MD5值
        
        FileTransferSession() : shared_memory(nullptr), expected_size(0), received_bytes(0), shm_key(0) {}
    };
    
    // 使用客户端ID作为Key管理多个传输会话
    std::map<std::string, FileTransferSession*> active_sessions;    // 状态机
    
public:
    TestService() : dbus_service(nullptr), config_manager(nullptr) {
        // 创建配置管理器
        config_manager = new ConfigManager();
        
        // 从配置文件加载数据
        test_info_value = config_manager->LoadData();
        
        std::cout << "TestService 创建成功！" << std::endl;
    }
    
    ~TestService() {
        if (dbus_service) {
            delete dbus_service;
        }
        
        if (config_manager) {
            delete config_manager;
        }
        
        // 清理所有活跃的文件传输会话
        for (auto& pair : active_sessions) {
            FileTransferSession* session = pair.second;
            if (session) {
                if (session->shared_memory) {
                    delete session->shared_memory;
                }
                if (session->file_stream.is_open()) {
                    session->file_stream.close();
                }
                delete session;
            }
        }
        active_sessions.clear();
    }
    
    /**
     * @brief 初始化D-Bus服务
     */
    bool InitializeDBus() {
        dbus_service = new DBusService();
        
        // 初始化D-Bus连接
        if (!dbus_service->Initialize()) {
            std::cout << "D-Bus初始化失败" << std::endl;
            return false;
        }
        
        // 注册服务
        if (!dbus_service->RegisterService("com.cvte.TestService", 
                                          "/com/cvte/TestService",
                                          "com.cvte.TestService")) {
            std::cout << "D-Bus服务注册失败" << std::endl;
            return false;
        }
        
        // 设置方法调用处理器
        dbus_service->SetMethodHandler([this](const std::string& method_name, 
                                             GVariant* parameters, 
                                             GDBusMethodInvocation* invocation) {
            this->HandleMethodCall(method_name, parameters, invocation);
        });
        
        std::cout << "D-Bus服务初始化完成，广播功能已启用" << std::endl;
        return true;
    }
    
    /**
     * @brief 启动服务
     */
    void Run() {
        if (dbus_service) {
            dbus_service->Run();
        }
    }
    
    virtual bool SetTestBool(bool param) override {
        test_info_value.bool_param = param;
        std::cout << "SetTestBool 调用成功：" << (param ? "true" : "false") << std::endl;
        
        // 持久化到配置文件
        if (config_manager) {
            config_manager->SaveData(test_info_value);
        }
        
        // 发送广播通知
        if (dbus_service) {
            dbus_service->SendBoolChangedSignal(param);
        } else {
            std::cout << "警告：D-Bus服务未初始化，无法发送广播" << std::endl;
        }
        
        return true;
    }
    
    virtual bool GetTestBool() override {
        std::cout << "GetTestBool 调用：返回 " << (test_info_value.bool_param ? "true" : "false") << std::endl;
        return test_info_value.bool_param;
    }
    
    virtual bool SetTestInt(int param) override {
        test_info_value.int_param = param;
        std::cout << "SetTestInt 调用成功：" << param << std::endl;
        
        // 持久化到配置文件
        if (config_manager) {
            config_manager->SaveData(test_info_value);
        }
        
        if (dbus_service) {
            dbus_service->SendIntChangedSignal(param);
        } else {
            std::cout << "警告：D-Bus服务未初始化，无法发送广播" << std::endl;
        }
        
        return true;
    }
    
    virtual int GetTestInt() override {
        std::cout << "GetTestInt 调用：返回 " << test_info_value.int_param << std::endl;
        return test_info_value.int_param;
    }
    
    virtual bool SetTestDouble(double param) override {
        test_info_value.double_param = param;
        std::cout << "SetTestDouble 调用成功：" << param << std::endl;
        
        // 持久化到配置文件
        if (config_manager) {
            config_manager->SaveData(test_info_value);
        }
        
        if (dbus_service) {
            dbus_service->SendDoubleChangedSignal(param);
        } else {
            std::cout << "警告：D-Bus服务未初始化，无法发送广播" << std::endl;
        }
        
        return true;
    }
    
    virtual double GetTestDouble() override {
        std::cout << "GetTestDouble 调用：返回 " << test_info_value.double_param << std::endl;
        return test_info_value.double_param;
    }
    
    virtual bool SetTestString(std::string param) override {
        test_info_value.string_param = param;
        std::cout << "SetTestString 调用成功：" << param << std::endl;
        
        // 持久化到配置文件
        if (config_manager) {
            config_manager->SaveData(test_info_value);
        }
        
        if (dbus_service) {
            dbus_service->SendStringChangedSignal(param);
        } else {
            std::cout << "警告：D-Bus服务未初始化，无法发送广播" << std::endl;
        }
        
        return true;
    }
    
    virtual std::string GetTestString() override {
        std::cout << "GetTestString 调用：返回 " << test_info_value.string_param << std::endl;
        return test_info_value.string_param;
    }
    
    virtual bool SetTestInfo(TestInfo param) override {
        test_info_value = param;
        std::cout << "SetTestInfo 调用成功：" << std::endl;
        std::cout << "  bool_param: " << (param.bool_param ? "true" : "false") << std::endl;
        std::cout << "  int_param: " << param.int_param << std::endl;
        std::cout << "  double_param: " << param.double_param << std::endl;
        std::cout << "  string_param: " << param.string_param << std::endl;
        
        // 持久化到配置文件
        if (config_manager) {
            config_manager->SaveData(test_info_value);
        }
        
        if (dbus_service) {
            dbus_service->SendTestInfoChangedSignal(param);
        } else {
            std::cout << "警告：D-Bus服务未初始化，无法发送广播" << std::endl;
        }
        
        return true;
    }
    
    virtual TestInfo GetTestInfo() override {
        std::cout << "GetTestInfo 调用：返回TestInfo结构体" << std::endl;
        return test_info_value;
    }
    
    virtual bool SendFile(const std::string& file_path) override {
        // Server端不直接调用此方法，这里提供一个简单实现
        std::cout << "Server端不支持直接调用SendFile方法" << std::endl;
        return false;
    }

private:

    
    /**
     * @brief 处理开始文件传输请求
     */
    bool HandleStartFileTransfer(const FileInfo& file_info, std::string& session_id, key_t& shm_key, int client_pid = 0) {
        // 记录接收开始时间
        auto start_time = std::chrono::high_resolution_clock::now();
        std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(start_time.time_since_epoch()).count() 
                  << "] 开始接收文件: " << file_info.filename << " (" << file_info.file_size << " 字节)" << std::endl;
        
        // 生成会话ID和共享内存Key
        if (client_pid > 0) {
            session_id = "client_" + std::to_string(client_pid);
        } else {
            std::cout << "错误：客户端PID无效" << std::endl;
            return false;
        }
        shm_key = SharedMemory::GenerateUniqueKey();
        
        // 创建新的传输会话
        FileTransferSession* session = new FileTransferSession();
        session->client_id = session_id;
        session->filename = file_info.filename;
        session->expected_size = file_info.file_size;
        session->received_bytes = 0;
        session->shm_key = shm_key;
        session->original_md5 = file_info.md5_hash;  // 保存原始MD5
        
        // 初始化专用共享内存
        session->shared_memory = new SharedMemory(shm_key);
        if (!session->shared_memory->CreateSharedMemory()) {
            std::cout << "共享内存创建失败，文件传输功能不可用" << std::endl;
            delete session->shared_memory;
            delete session;
            return false;
        }
        
        // 创建接收目录
        struct stat st = {0};
        if (stat("received_files", &st) == -1) {
            if (mkdir("received_files", 0755) != 0) {
                std::cout << "创建接收目录失败" << std::endl;
                delete session->shared_memory;
                delete session;
                return false;
            }
        }
        
        // 二进制方式打开文件准备写入
        std::string full_path = "received_files/" + session->filename;
        session->file_stream.open(full_path, std::ios::binary);
        if (!session->file_stream.is_open()) {
            std::cout << "无法创建文件: " << full_path << std::endl;
            delete session->shared_memory;
            delete session;
            return false;
        }
        
        // 将会话添加到活跃会话列表
        active_sessions[session_id] = session;
        
        // 在session中记录开始时间
        session->received_bytes = 0;  // 重置，用于存储开始时间戳
        
        return true;
    }
    
    /**
     * @brief 处理接收文件数据包
     */
    bool HandleSendFilePackage(const std::string& session_id) {
        // 查找对应的传输会话
        auto it = active_sessions.find(session_id);
        if (it == active_sessions.end()) {
            std::cout << "未找到会话ID: " << session_id << std::endl;
            return false;
        }
        
        FileTransferSession* session = it->second;
        if (!session || !session->shared_memory) {
            std::cout << "会话状态异常: " << session_id << std::endl;
            return false;
        }
        
        if (!session->file_stream.is_open()) {
            std::cout << "文件未打开，会话: " << session_id << std::endl;
            return false;
        }
        
        // 从专用共享内存读取数据
        unsigned char buffer[1024];
        size_t actual_size = 0;
        
        if (!session->shared_memory->ReadData(buffer, actual_size)) {
            std::cout << "从共享内存读取数据失败，会话: " << session_id << std::endl;
            return false;
        }
        
        // 直接写入文件（二进制方式）
        session->file_stream.write(reinterpret_cast<const char*>(buffer), actual_size);
        if (session->file_stream.fail()) {
            std::cout << "写入文件失败，会话: " << session_id << std::endl;
            return false;
        }
        
        // 更新已接收字节数
        session->received_bytes += actual_size;
        
        // 不显示每个数据包的接收信息以提高效率
        
        // 检查是否接收完成
        if (session->received_bytes >= session->expected_size) {
            session->file_stream.close();
            
            // 记录接收完成时间
            auto end_time = std::chrono::high_resolution_clock::now();
            std::cout << "[" << std::chrono::duration_cast<std::chrono::milliseconds>(end_time.time_since_epoch()).count() 
                      << "] 接收完成: " << session->filename << std::endl;
            
            // MD5校验
            std::string full_path = "received_files/" + session->filename;
            std::string received_md5 = CalculateMD5(full_path);
            if (received_md5 == session->original_md5) {
                std::cout << "MD5校验通过: " << session->filename << std::endl;
            } else {
                std::cout << "MD5校验失败: " << session->filename << std::endl;
                std::cout << "  原始MD5: " << session->original_md5 << std::endl;
                std::cout << "  接收MD5: " << received_md5 << std::endl;
            }
            
            // 清理会话资源
            CleanupSession(session_id);
        }
        
        return true;
    }
    
    /**
     * @brief 清理传输会话
     */
    void CleanupSession(const std::string& session_id) {
        auto it = active_sessions.find(session_id);
        if (it != active_sessions.end()) {
            FileTransferSession* session = it->second;
            if (session) {
                // 释放共享内存
                if (session->shared_memory) {
                    delete session->shared_memory;
                }
                
                // 关闭文件流
                if (session->file_stream.is_open()) {
                    session->file_stream.close();
                }
                
                delete session;
            }
            
            // 从活跃会话列表中移除
            active_sessions.erase(it);
        }
    }
    /**
     * @brief 处理D-Bus方法调用
     */
    void HandleMethodCall(const std::string& method_name, 
                         GVariant* parameters, 
                         GDBusMethodInvocation* invocation) {
        
        if (method_name == "SetTestBool") {
            gboolean param;
            g_variant_get(parameters, "(b)", &param);
            bool result = SetTestBool(param ? true : false);
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "GetTestBool") {
            bool result = GetTestBool();
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "SetTestInt") {
            gint32 param;
            g_variant_get(parameters, "(i)", &param);
            bool result = SetTestInt(param);
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "GetTestInt") {
            int result = GetTestInt();
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(i)", result));
        }
        else if (method_name == "SetTestDouble") {
            gdouble param;
            g_variant_get(parameters, "(d)", &param);
            bool result = SetTestDouble(param);
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "GetTestDouble") {
            double result = GetTestDouble();
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(d)", result));
        }
        else if (method_name == "SetTestString") {
            const gchar* param;
            g_variant_get(parameters, "(s)", &param);
            bool result = SetTestString(std::string(param));
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "GetTestString") {
            std::string result = GetTestString();
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(s)", result.c_str()));
        }
        else if (method_name == "SetTestInfo") {
            gboolean bool_param;
            gint32 int_param;
            gdouble double_param;
            const gchar* string_param;
            
            g_variant_get(parameters, "((bids))", &bool_param, &int_param, &double_param, &string_param);
            
            TestInfo testinfo;
            testinfo.bool_param = bool_param ? true : false;
            testinfo.int_param = int_param;
            testinfo.double_param = double_param;
            testinfo.string_param = std::string(string_param);
            
            bool result = SetTestInfo(testinfo);
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else if (method_name == "GetTestInfo") {
            TestInfo result = GetTestInfo();
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("((bids))", 
                                                    result.bool_param ? TRUE : FALSE,
                                                    result.int_param,
                                                    result.double_param,
                                                    result.string_param.c_str()));
        }
        else if (method_name == "StartFileTransfer") {
            const gchar* filename;
            const gchar* file_date;
            guint64 file_size;
            const gchar* md5_hash;
            gint32 client_pid;
            g_variant_get(parameters, "((sstsi))", &filename, &file_date, &file_size, &md5_hash, &client_pid);
            
            FileInfo file_info;
            file_info.filename = std::string(filename);
            file_info.file_date = std::string(file_date);
            file_info.file_size = static_cast<size_t>(file_size);
            file_info.md5_hash = std::string(md5_hash);
            
            std::string session_id;
            key_t shm_key;
            bool result = HandleStartFileTransfer(file_info, session_id, shm_key, client_pid);
            
            // 返回结果和共享内存Key
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(bt)", 
                                                    result ? TRUE : FALSE,
                                                    static_cast<guint64>(shm_key)));
        }
        else if (method_name == "SendFilePackage") {
            const gchar* session_id;
            g_variant_get(parameters, "(s)", &session_id);
            
            bool result = HandleSendFilePackage(std::string(session_id));
            g_dbus_method_invocation_return_value(invocation, 
                                                g_variant_new("(b)", result ? TRUE : FALSE));
        }
        else {
            g_dbus_method_invocation_return_error(invocation, G_DBUS_ERROR, 
                                                G_DBUS_ERROR_UNKNOWN_METHOD, 
                                                "未知方法：%s", method_name.c_str());
        }
    }
};

// 全局服务实例
static TestService* g_test_service = nullptr;

int main() {
    std::cout << "启动 TestService D-Bus 服务器..." << std::endl;
    
    // 创建服务实例
    g_test_service = new TestService();
    
    // 初始化D-Bus服务
    if (!g_test_service->InitializeDBus()) {
        delete g_test_service;
        return 1;
    }
    
    std::cout << "TestService 服务器启动成功！" << std::endl;
    std::cout << "服务名：com.cvte.TestService" << std::endl;
    std::cout << "对象路径：/com/cvte/TestService" << std::endl;
    
    // 启动服务循环
    g_test_service->Run();
    
    // 清理资源
    delete g_test_service;
    
    return 0;
}