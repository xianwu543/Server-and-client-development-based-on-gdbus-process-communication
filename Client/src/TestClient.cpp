#include <iostream>
#include <gio/gio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include "../include/ITestService.h"
#include "../include/ITestListener.h"
#include "../../Service/include/SharedMemory.h"
class TestServiceClient : public ITestService, public ITestListener 
{
private:
    GDBusConnection* conn;
    guint signal_subscription_id;
    
public:
    TestServiceClient() : conn(nullptr), signal_subscription_id(0) {
        std::cout << "启动TestServiceClient..." << std::endl;
        
        conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, nullptr);
        if (conn) {
            std::cout << "D-Bus连接成功" << std::endl;
            SubscribeToSignals();
        } else {
            std::cerr << "D-Bus连接失败" << std::endl;
        }
    }
    
    ~TestServiceClient() {
        if (signal_subscription_id > 0) {
            g_dbus_connection_signal_unsubscribe(conn, signal_subscription_id);
        }
        if (conn) g_object_unref(conn);
    }
    
    bool IsConnected() {
        return conn != nullptr;
    }
    
    virtual bool SetTestBool(bool param) override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用SetTestBool" << std::endl;
            return false;
        }
        
        std::cout << "调用 SetTestBool(" << (param ? "true" : "false") << ")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(  // ←←← 注意这里是 _sync 同步调用！
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SetTestBool",
            g_variant_new("(b)", param ? TRUE : FALSE),
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000,
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "SetTestBool 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool success = return_value ? true : false;
        std::cout << "SetTestBool 调用结果：" << (success ? "成功" : "失败") << std::endl;
        return success;
    }
    
    virtual bool GetTestBool() override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用GetTestBool" << std::endl;
            return false;
        }
        
        std::cout << "调用 GetTestBool()" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService", 
            "com.cvte.TestService",
            "GetTestBool",
            nullptr,
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000, 
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "GetTestBool 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool value = return_value ? true : false;
        std::cout << "GetTestBool 调用结果：" << (value ? "true" : "false") << std::endl;
        return value;
    }
    
    virtual bool SetTestInt(int param) override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用SetTestInt" << std::endl;
            return false;
        }
        
        std::cout << "调用 SetTestInt(" << param << ")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SetTestInt",
            g_variant_new("(i)", param),
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000,
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "SetTestInt 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool success = return_value ? true : false;
        std::cout << "SetTestInt 调用结果：" << (success ? "成功" : "失败") << std::endl;
        return success;
    }
    
    virtual int GetTestInt() override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用GetTestInt" << std::endl;
            return 0;
        }
        
        std::cout << "调用 GetTestInt()" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService", 
            "com.cvte.TestService",
            "GetTestInt",
            nullptr,
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000, 
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "GetTestInt 调用失败" << std::endl;
            return 0;
        }
        
        gint32 return_value;
        g_variant_get(result, "(i)", &return_value);
        g_variant_unref(result);
        
        std::cout << "GetTestInt 调用结果：" << return_value << std::endl;
        return return_value;
    }
    
    virtual bool SetTestDouble(double param) override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用SetTestDouble" << std::endl;
            return false;
        }
        
        std::cout << "调用 SetTestDouble(" << param << ")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SetTestDouble",
            g_variant_new("(d)", param),
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000,
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "SetTestDouble 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool success = return_value ? true : false;
        std::cout << "SetTestDouble 调用结果：" << (success ? "成功" : "失败") << std::endl;
        return success;
    }
    
    virtual double GetTestDouble() override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用GetTestDouble" << std::endl;
            return 0.0;
        }
        
        std::cout << "调用 GetTestDouble()" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService", 
            "com.cvte.TestService",
            "GetTestDouble",
            nullptr,
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000, 
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "GetTestDouble 调用失败" << std::endl;
            return 0.0;
        }
        
        gdouble return_value;
        g_variant_get(result, "(d)", &return_value);
        g_variant_unref(result);
        
        std::cout << "GetTestDouble 调用结果：" << return_value << std::endl;
        return return_value;
    }
    
    virtual bool SetTestString(std::string param) override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用SetTestString" << std::endl;
            return false;
        }
        
        std::cout << "调用 SetTestString(" << param << ")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SetTestString",
            g_variant_new("(s)", param.c_str()),
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000,
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "SetTestString 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool success = return_value ? true : false;
        std::cout << "SetTestString 调用结果：" << (success ? "成功" : "失败") << std::endl;
        return success;
    }
    
    virtual std::string GetTestString() override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用GetTestString" << std::endl;
            return "";
        }
        
        std::cout << "调用 GetTestString()" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService", 
            "com.cvte.TestService",
            "GetTestString",
            nullptr,
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000, 
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "GetTestString 调用失败" << std::endl;
            return "";
        }
        
        const gchar* return_value;
        g_variant_get(result, "(s)", &return_value);
        std::string str_result(return_value);
        g_variant_unref(result);
        
        std::cout << "GetTestString 调用结果：" << str_result << std::endl;
        return str_result;
    }
    
    virtual bool SetTestInfo(TestInfo param) override {
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用SetTestInfo" << std::endl;
            return false;
        }
        
        std::cout << "调用 SetTestInfo()" << std::endl;
        std::cout << "  bool_param: " << (param.bool_param ? "true" : "false") << std::endl;
        std::cout << "  int_param: " << param.int_param << std::endl;
        std::cout << "  double_param: " << param.double_param << std::endl;
        std::cout << "  string_param: " << param.string_param << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService",
            "com.cvte.TestService",
            "SetTestInfo",
            g_variant_new("((bids))", 
                param.bool_param ? TRUE : FALSE,
                param.int_param,
                param.double_param,
                param.string_param.c_str()),
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000,
            nullptr, 
            nullptr
        );
        
        if (!result) {
            std::cerr << "SetTestInfo 调用失败" << std::endl;
            return false;
        }
        
        gboolean return_value;
        g_variant_get(result, "(b)", &return_value);
        g_variant_unref(result);
        
        bool success = return_value ? true : false;
        std::cout << "SetTestInfo 调用结果：" << (success ? "成功" : "失败") << std::endl;
        return success;
    }
    
    virtual TestInfo GetTestInfo() override {
        TestInfo result;
        result.bool_param = false;
        result.int_param = 0;
        result.double_param = 0.0;
        result.string_param = "";
        
        if (!conn) {
            std::cerr << "D-Bus未连接，无法调用GetTestInfo" << std::endl;
            return result;
        }
        
        std::cout << "调用 GetTestInfo()" << std::endl;
        
        GVariant* dbus_result = g_dbus_connection_call_sync(
            conn,
            "com.cvte.TestService",
            "/com/cvte/TestService", 
            "com.cvte.TestService",
            "GetTestInfo",
            nullptr,
            nullptr, 
            G_DBUS_CALL_FLAGS_NONE, 
            5000, 
            nullptr, 
            nullptr
        );
        
        if (!dbus_result) {
            std::cerr << "GetTestInfo 调用失败" << std::endl;
            return result;
        }
        
        gboolean bool_param;
        gint32 int_param;
        gdouble double_param;
        const gchar* string_param;
        
        g_variant_get(dbus_result, "((bids))", &bool_param, &int_param, &double_param, &string_param);
        g_variant_unref(dbus_result);
        
        result.bool_param = bool_param ? true : false;
        result.int_param = int_param;
        result.double_param = double_param;
        result.string_param = std::string(string_param);
        
        std::cout << "GetTestInfo 调用结果：" << std::endl;
        std::cout << "  bool_param: " << (result.bool_param ? "true" : "false") << std::endl;
        std::cout << "  int_param: " << result.int_param << std::endl;
        std::cout << "  double_param: " << result.double_param << std::endl;
        std::cout << "  string_param: " << result.string_param << std::endl;
        
        return result;
    }
    
    virtual bool SendFile(const std::string& file_path) override {
        std::cout << "SendFile 调用：文件路径=" << file_path << std::endl;
        
        if (!conn) {
            std::cerr << "D-Bus未连接，无法发送文件" << std::endl;
            return false;
        }
        
        // 检查文件是否存在
        struct stat file_stat;
        if (stat(file_path.c_str(), &file_stat) != 0) {
            std::cerr << "文件不存在：" << file_path << std::endl;
            return false;
        }
        
        // 获取文件信息
        FileInfo file_info = GetFileInfo(file_path);
        
        // 开始文件传输，获取会话ID和共享内存Key
        std::string session_id;
        key_t shm_key;
        if (!StartFileTransfer(file_info, session_id, shm_key)) {
            std::cerr << "启动文件传输失败" << std::endl;
            return false;
        }
        
        // 初始化共享内存（Client端连接到Server创建的指定共享内存）
        SharedMemory* shared_memory = new SharedMemory(shm_key);
        if (!shared_memory->ConnectToSharedMemory()) {
            std::cerr << "共享内存连接失败，文件传输功能不可用" << std::endl;
            delete shared_memory;
            return false;
        }
        
        // 发送文件数据
        bool result = SendFileData(file_path, file_info.file_size, shared_memory, session_id);
        
        // 释放共享内存
        delete shared_memory;
        std::cout << "共享内存已释放" << std::endl;
        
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
        // 启动文件传输
        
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
            std::cerr << "StartFileTransfer D-Bus调用失败" << std::endl;
            return false;
        }
        
        gboolean server_result;
        guint64 returned_shm_key;
        g_variant_get(result, "(bt)", &server_result, &returned_shm_key);
        
        if (!server_result) {
            std::cerr << "Server端文件传输初始化失败" << std::endl;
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
     * @brief 发送文件数据的具体实现（参考您提供的代码）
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
        char buffer[1024];     // 存放读取数据的buffer（1KB匹配共享内存大小）
        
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
                std::cerr << "写入共享内存失败" << std::endl;
                fin.close();
                return false;
            }
            
            // 通知Server接收数据包
            if (!SendFilePackage(session_id)) {
                std::cerr << "发送数据包失败" << std::endl;
                fin.close();
                return false;
            }
            
            // 计算文件已读取的字节总数，如果文件已读完，跳出循环
            totalbytes += onread;
                        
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
            5000,
            nullptr,
            nullptr
        );
        
        if (!result) {
            std::cerr << "SendFilePackage D-Bus调用失败" << std::endl;
            return false;
        }
        
        gboolean server_result;
        g_variant_get(result, "(b)", &server_result);
        g_variant_unref(result);
        
        return server_result ? true : false;
    }

public:
    virtual void OnTestBoolChanged(bool param) override {
        std::cout << "收到广播通知！bool值已变更为：" << (param ? "true" : "false") << std::endl;
    }
    
    virtual void OnTestIntChanged(int param) override {
        std::cout << "收到广播通知！int值已变更为：" << param << std::endl;
    }
    
    virtual void OnTestDoubleChanged(double param) override {
        std::cout << "收到广播通知！double值已变更为：" << param << std::endl;
    }
    
    virtual void OnTestStringChanged(std::string param) override {
        std::cout << "收到广播通知！string值已变更为：" << param << std::endl;
    }
    
    virtual void OnTestInfoChanged(TestInfo param) override {
        std::cout << "收到广播通知！TestInfo已变更：" << std::endl;
        std::cout << "  bool_param: " << (param.bool_param ? "true" : "false") << std::endl;
        std::cout << "  int_param: " << param.int_param << std::endl;
        std::cout << "  double_param: " << param.double_param << std::endl;
        std::cout << "  string_param: " << param.string_param << std::endl;
    }
    

private:
    void SubscribeToSignals() {
        if (!conn) return;
        
        std::cout << "开始订阅D-Bus信号..." << std::endl;
        
        signal_subscription_id = g_dbus_connection_signal_subscribe(
            conn,
            "com.cvte.TestService",
            "com.cvte.TestService",
            nullptr,  // 订阅所有信号
            "/com/cvte/TestService",
            nullptr,
            G_DBUS_SIGNAL_FLAGS_NONE,
            OnSignalReceived,
            this,
            nullptr
        );
        
        if (signal_subscription_id > 0) {
            std::cout << "信号订阅成功！" << std::endl;
        } else {
            std::cerr << "信号订阅失败" << std::endl;
        }
    }
    
    static void OnSignalReceived(GDBusConnection* connection,
                                const gchar* sender_name,
                                const gchar* object_path,
                                const gchar* interface_name,
                                const gchar* signal_name,
                                GVariant* parameters,
                                gpointer user_data) {
        
        TestServiceClient* client = static_cast<TestServiceClient*>(user_data);
        
        std::cout << "收到D-Bus信号：" << signal_name << std::endl;
        
        if (g_strcmp0(signal_name, "OnTestBoolChanged") == 0) {
            gboolean param;
            g_variant_get(parameters, "(b)", &param);
            client->OnTestBoolChanged(param ? true : false);
        }
        else if (g_strcmp0(signal_name, "OnTestIntChanged") == 0) {
            gint32 param;
            g_variant_get(parameters, "(i)", &param);
            client->OnTestIntChanged(param);
        }
        else if (g_strcmp0(signal_name, "OnTestDoubleChanged") == 0) {
            gdouble param;
            g_variant_get(parameters, "(d)", &param);
            client->OnTestDoubleChanged(param);
        }
        else if (g_strcmp0(signal_name, "OnTestStringChanged") == 0) {
            const gchar* param;
            g_variant_get(parameters, "(s)", &param);
            client->OnTestStringChanged(std::string(param));
        }
        else if (g_strcmp0(signal_name, "OnTestInfoChanged") == 0) {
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
            
            client->OnTestInfoChanged(testinfo);
        }
    }
};

int main() {
    std::cout << "启动 TestService 客户端..." << std::endl;
    
    TestServiceClient client;
    
    if (!client.IsConnected()) {
        std::cerr << "客户端连接失败，请确保服务端已启动" << std::endl;
        return 1;
    }
    
    std::cout << "客户端连接成功！" << std::endl;
    std::cout << "进入手动交互模式..." << std::endl;
    
    while (true) {
        std::cout << "\n=== TestService 客户端交互菜单 ===" << std::endl;
        std::cout << "Bool类型操作：" << std::endl;
        std::cout << "1. SetTestBool(true)" << std::endl;
        std::cout << "2. SetTestBool(false)" << std::endl;
        std::cout << "3. GetTestBool()" << std::endl;
        std::cout << "Int类型操作：" << std::endl;
        std::cout << "4. SetTestInt(自定义值)" << std::endl;
        std::cout << "5. GetTestInt()" << std::endl;
        std::cout << "Double类型操作：" << std::endl;
        std::cout << "6. SetTestDouble(自定义值)" << std::endl;
        std::cout << "7. GetTestDouble()" << std::endl;
        std::cout << "String类型操作：" << std::endl;
        std::cout << "8. SetTestString(自定义值)" << std::endl;
        std::cout << "9. GetTestString()" << std::endl;
        std::cout << "TestInfo结构体操作：" << std::endl;
        std::cout << "10. SetTestInfo(自定义结构体)" << std::endl;
        std::cout << "11. GetTestInfo()" << std::endl;
        std::cout << "文件传输操作：" << std::endl;
        std::cout << "12. SendFile(发送文件到服务端)" << std::endl;
        std::cout << "0. 退出" << std::endl;
        std::cout << "请选择操作: ";
        
        int choice;
        std::cin >> choice;
        
        // 处理D-Bus事件，确保能接收广播
        for (int i = 0; i < 5; i++) {
            g_main_context_iteration(nullptr, FALSE);
        }
        
        switch (choice) {
            case 1: {
                std::cout << "\n执行 SetTestBool(true)..." << std::endl;
                bool result = client.SetTestBool(true);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);// 多次10次检查消息队列
                    usleep(10000); // 10ms
                }
                break;
            }
            case 2: {
                std::cout << "\n执行 SetTestBool(false)..." << std::endl;
                bool result = client.SetTestBool(false);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);
                    usleep(10000); // 10ms
                }
                break;
            }
            case 3: {
                std::cout << "\n执行 GetTestBool()..." << std::endl;
                bool result = client.GetTestBool();
                std::cout << "当前值：" << (result ? "true" : "false") << std::endl;
                break;
            }
            case 4: {
                int value;
                std::cout << "\n请输入int值: ";
                std::cin >> value;
                std::cout << "执行 SetTestInt(" << value << ")..." << std::endl;
                bool result = client.SetTestInt(value);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);
                    usleep(10000); // 10ms
                }
                break;
            }
            case 5: {
                std::cout << "\n执行 GetTestInt()..." << std::endl;
                int result = client.GetTestInt();
                std::cout << "当前值：" << result << std::endl;
                break;
            }
            case 6: {
                double value;
                std::cout << "\n请输入double值: ";
                std::cin >> value;
                std::cout << "执行 SetTestDouble(" << value << ")..." << std::endl;
                bool result = client.SetTestDouble(value);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);
                    usleep(10000); // 10ms
                }
                break;
            }
            case 7: {
                std::cout << "\n执行 GetTestDouble()..." << std::endl;
                double result = client.GetTestDouble();
                std::cout << "当前值：" << result << std::endl;
                break;
            }
            case 8: {
                std::string value;
                std::cout << "\n请输入string值: ";
                std::cin >> value;
                std::cout << "执行 SetTestString(" << value << ")..." << std::endl;
                bool result = client.SetTestString(value);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);
                    usleep(10000); // 10ms
                }
                break;
            }
            case 9: {
                std::cout << "\n执行 GetTestString()..." << std::endl;
                std::string result = client.GetTestString();
                std::cout << "当前值：" << result << std::endl;
                break;
            }
            case 10: {
                TestInfo testinfo;
                std::cout << "\n请输入TestInfo各字段值：" << std::endl;
                
                int bool_input;
                std::cout << "bool_param (0=false, 1=true): ";
                std::cin >> bool_input;
                testinfo.bool_param = (bool_input != 0);
                
                std::cout << "int_param: ";
                std::cin >> testinfo.int_param;
                
                std::cout << "double_param: ";
                std::cin >> testinfo.double_param;
                
                std::cout << "string_param: ";
                std::cin >> testinfo.string_param;
                
                std::cout << "执行 SetTestInfo()..." << std::endl;
                bool result = client.SetTestInfo(testinfo);
                std::cout << "操作结果：" << (result ? "成功" : "失败") << std::endl;
                
                // 处理广播信号
                for (int i = 0; i < 10; i++) {
                    g_main_context_iteration(nullptr, FALSE);
                    usleep(10000); // 10ms
                }
                break;
            }
            case 11: {
                std::cout << "\n执行 GetTestInfo()..." << std::endl;
                TestInfo result = client.GetTestInfo();
                break;
            }
            case 12: {
                std::string file_path;
                std::cout << "\n请输入要发送的文件路径: ";
                std::cin >> file_path;
                std::cout << "执行 SendFile(" << file_path << ")..." << std::endl;
                bool result = client.SendFile(file_path);
                std::cout << "文件传输结果：" << (result ? "成功" : "失败") << std::endl;
                break;
            }
            case 0: {
                std::cout << "退出客户端..." << std::endl;
                return 0;
            }
            default: {
                std::cout << "无效选择，请重新选择！" << std::endl;
                break;
            }
        }
    }
    
    return 0;
}