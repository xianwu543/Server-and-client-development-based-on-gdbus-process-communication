#pragma once
#include <gio/gio.h>
#include <functional>
#include <string>
#include "ITestService.h"

/**
 * @brief D-Bus通信服务封装类
 * 
 * 封装所有D-Bus相关的底层操作，为业务逻辑提供简洁的接口
 */
class DBusService {
public:
    // 方法调用处理回调类型
    using MethodHandler = std::function<void(const std::string& method_name, 
                                           GVariant* parameters, 
                                           GDBusMethodInvocation* invocation)>;

    DBusService();
    ~DBusService();
    
    /**
     * @brief 初始化D-Bus连接
     * @return true 成功，false 失败
     */
    bool Initialize();
    
    /**
     * @brief 注册D-Bus服务
     * @param service_name 服务名称，如 "com.cvte.TestService"
     * @param object_path 对象路径，如 "/com/cvte/TestService"
     * @param interface_name 接口名称，如 "com.cvte.TestService"
     * @return true 成功，false 失败
     */
    bool RegisterService(const std::string& service_name,
                        const std::string& object_path,
                        const std::string& interface_name);
    
    /**
     * @brief 设置方法调用处理器
     * @param handler 处理函数
     */
    void SetMethodHandler(MethodHandler handler);
    
    /**
     * @brief 发送各种类型变更信号
     */
    void SendBoolChangedSignal(bool value);
    void SendIntChangedSignal(int value);
    void SendDoubleChangedSignal(double value);
    void SendStringChangedSignal(const std::string& value);
    void SendTestInfoChangedSignal(const TestInfo& value);
    
    /**
     * @brief 启动服务循环
     */
    void Run();
    
    /**
     * @brief 停止服务
     */
    void Stop();

private:
    GDBusConnection* conn;
    GMainLoop* main_loop;
    guint registration_id;
    guint owner_id;
    MethodHandler method_handler;
    
    std::string service_name;
    std::string object_path;
    std::string interface_name;
    
    // D-Bus接口XML定义
    static const char* GetIntrospectionXML();
    
    // 静态回调函数
    static void OnMethodCall(GDBusConnection* connection,
                           const gchar* sender,
                           const gchar* object_path,
                           const gchar* interface_name,
                           const gchar* method_name,
                           GVariant* parameters,
                           GDBusMethodInvocation* invocation,
                           gpointer user_data);
    
    static void OnBusAcquired(GDBusConnection* connection,
                            const gchar* name,
                            gpointer user_data);
    
    static void OnNameAcquired(GDBusConnection* connection,
                             const gchar* name,
                             gpointer user_data);
    
    static void OnNameLost(GDBusConnection* connection,
                         const gchar* name,
                         gpointer user_data);
};