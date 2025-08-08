#include "../include/DBusService.h"
#include "../include/ConfigManager.h"
#include <iostream>

// D-Bus接口XML定义（从配置文件加载）
const char* DBusService::GetIntrospectionXML() {
    static std::string cached_xml;
    static bool loaded = false;
    
    if (!loaded) {
        ConfigManager config_manager;
        cached_xml = config_manager.LoadDBusInterfaceXML();
        loaded = true;
        std::cout << "D-Bus接口XML已从配置文件加载" << std::endl;
    }
    
    return cached_xml.c_str();
}

DBusService::DBusService() 
    : conn(nullptr), main_loop(nullptr), registration_id(0), owner_id(0) {
}

DBusService::~DBusService() {
    Stop();
}

bool DBusService::Initialize() {
    GError* error = nullptr;
    
    // 获取D-Bus连接
    conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, &error);
    if (!conn) {
        std::cout << "D-Bus连接失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        return false;
    }
    
    std::cout << "D-Bus连接初始化成功" << std::endl;
    return true;
}

bool DBusService::RegisterService(const std::string& service_name,
                                 const std::string& object_path,
                                 const std::string& interface_name) {
    this->service_name = service_name;
    this->object_path = object_path;
    this->interface_name = interface_name;
    
    GError* error = nullptr;
    
    // 解析XML接口定义
    GDBusNodeInfo* introspection_data = g_dbus_node_info_new_for_xml(GetIntrospectionXML(), &error);
    if (!introspection_data) {
        std::cout << "XML解析失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        return false;
    }
    
    // 注册对象
    static const GDBusInterfaceVTable vtable = { OnMethodCall, nullptr, nullptr };
    
    registration_id = g_dbus_connection_register_object(
        conn,
        object_path.c_str(),
        introspection_data->interfaces[0],
        &vtable,
        this,  // user_data传递this指针
        nullptr,
        &error
    );
    
    if (registration_id == 0) {
        std::cout << "对象注册失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        g_dbus_node_info_unref(introspection_data);
        return false;
    }
    
    // 申请服务名称
    owner_id = g_bus_own_name(G_BUS_TYPE_SESSION,
                             service_name.c_str(),
                             G_BUS_NAME_OWNER_FLAGS_NONE,
                             OnBusAcquired,
                             OnNameAcquired,
                             OnNameLost,
                             this,
                             nullptr);
    
    g_dbus_node_info_unref(introspection_data);
    
    std::cout << "D-Bus服务注册成功" << std::endl;
    std::cout << "服务名：" << service_name << std::endl;
    std::cout << "对象路径：" << object_path << std::endl;
    
    return true;
}

void DBusService::SetMethodHandler(MethodHandler handler) {
    method_handler = handler;
}

void DBusService::SendBoolChangedSignal(bool value) {
    if (!conn) {
        std::cout << "警告：D-Bus连接未初始化，无法发送广播" << std::endl;
        return;
    }
    
    std::cout << "开始广播 OnTestBoolChanged 信号..." << std::endl;
    
    GError* error = nullptr;
    
    gboolean result = g_dbus_connection_emit_signal(
        conn,
        nullptr,
        object_path.c_str(),
        interface_name.c_str(),
        "OnTestBoolChanged",
        g_variant_new("(b)", value ? TRUE : FALSE),
        &error
    );
    
    if (!result || error) {
        std::cout << "信号发送失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
    } else {
        std::cout << "信号发送成功！" << std::endl;
    }
}

void DBusService::SendIntChangedSignal(int value) {
    if (!conn) {
        std::cout << "警告：D-Bus连接未初始化，无法发送广播" << std::endl;
        return;
    }
    
    std::cout << "开始广播 OnTestIntChanged 信号..." << std::endl;
    
    GError* error = nullptr;
    
    gboolean result = g_dbus_connection_emit_signal(
        conn,
        nullptr,
        object_path.c_str(),
        interface_name.c_str(),
        "OnTestIntChanged",
        g_variant_new("(i)", value),
        &error
    );
    
    if (!result || error) {
        std::cout << "信号发送失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
    } else {
        std::cout << "信号发送成功！" << std::endl;
    }
}

void DBusService::SendDoubleChangedSignal(double value) {
    if (!conn) {
        std::cout << "警告：D-Bus连接未初始化，无法发送广播" << std::endl;
        return;
    }
    
    std::cout << "开始广播 OnTestDoubleChanged 信号..." << std::endl;
    
    GError* error = nullptr;
    
    gboolean result = g_dbus_connection_emit_signal(
        conn,
        nullptr,
        object_path.c_str(),
        interface_name.c_str(),
        "OnTestDoubleChanged",
        g_variant_new("(d)", value),
        &error
    );
    
    if (!result || error) {
        std::cout << "信号发送失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
    } else {
        std::cout << "信号发送成功！" << std::endl;
    }
}

void DBusService::SendStringChangedSignal(const std::string& value) {
    if (!conn) {
        std::cout << "警告：D-Bus连接未初始化，无法发送广播" << std::endl;
        return;
    }
    
    std::cout << "开始广播 OnTestStringChanged 信号..." << std::endl;
    
    GError* error = nullptr;
    
    gboolean result = g_dbus_connection_emit_signal(
        conn,
        nullptr,
        object_path.c_str(),
        interface_name.c_str(),
        "OnTestStringChanged",
        g_variant_new("(s)", value.c_str()),
        &error
    );
    
    if (!result || error) {
        std::cout << "信号发送失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
    } else {
        std::cout << "信号发送成功！" << std::endl;
    }
}

void DBusService::SendTestInfoChangedSignal(const TestInfo& value) {
    if (!conn) {
        std::cout << "警告：D-Bus连接未初始化，无法发送广播" << std::endl;
        return;
    }
    
    std::cout << "开始广播 OnTestInfoChanged 信号..." << std::endl;
    
    GError* error = nullptr;
    
    gboolean result = g_dbus_connection_emit_signal(
        conn,
        nullptr,
        object_path.c_str(),
        interface_name.c_str(),
        "OnTestInfoChanged",
        g_variant_new("((bids))", 
            value.bool_param ? TRUE : FALSE,
            value.int_param,
            value.double_param,
            value.string_param.c_str()),
        &error
    );
    
    if (!result || error) {
        std::cout << "信号发送失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
    } else {
        std::cout << "信号发送成功！" << std::endl;
    }
}

void DBusService::Run() {
    main_loop = g_main_loop_new(nullptr, FALSE);
    std::cout << "D-Bus服务运行中，等待客户端连接..." << std::endl;
    g_main_loop_run(main_loop);
}

void DBusService::Stop() {
    if (main_loop) {
        g_main_loop_quit(main_loop);
        g_main_loop_unref(main_loop);
        main_loop = nullptr;
    }
    
    if (owner_id > 0) {
        g_bus_unown_name(owner_id);
        owner_id = 0;
    }
    
    if (registration_id > 0 && conn) {
        g_dbus_connection_unregister_object(conn, registration_id);
        registration_id = 0;
    }
    
    if (conn) {
        g_object_unref(conn);
        conn = nullptr;
    }
}

// 静态回调函数
void DBusService::OnMethodCall(GDBusConnection* connection,
                              const gchar* sender,
                              const gchar* object_path_param,
                              const gchar* interface_name_param,
                              const gchar* method_name,
                              GVariant* parameters,
                              GDBusMethodInvocation* invocation,
                              gpointer user_data) {
    
    DBusService* self = static_cast<DBusService*>(user_data);
    
    // std::cout << "收到D-Bus方法调用：" << method_name << std::endl;
    
    // 调用业务逻辑处理器
    if (self->method_handler) {
        self->method_handler(std::string(method_name), parameters, invocation);
    } else {
        g_dbus_method_invocation_return_error(invocation, G_DBUS_ERROR,
                                            G_DBUS_ERROR_FAILED,
                                            "方法处理器未设置");
    }
}

void DBusService::OnBusAcquired(GDBusConnection* connection,
                               const gchar* name,
                               gpointer user_data) {
    std::cout << "D-Bus总线已获取：" << name << std::endl;
}

void DBusService::OnNameAcquired(GDBusConnection* connection,
                                const gchar* name,
                                gpointer user_data) {
    std::cout << "D-Bus服务名已获取：" << name << std::endl;
}

void DBusService::OnNameLost(GDBusConnection* connection,
                           const gchar* name,
                           gpointer user_data) {
    std::cout << "D-Bus服务名丢失：" << name << std::endl;
}