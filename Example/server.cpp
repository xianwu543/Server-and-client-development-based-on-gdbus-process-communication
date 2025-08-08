// 简洁实用的 D-Bus 服务器 - 适合项目开发
#include <iostream>
#include <gio/gio.h>

// 接口定义 - 告诉 D-Bus 我们支持什么方法和信号
static const char introspection_xml[] =
  "<node>"
  "  <interface name='com.example.MyService'>"
  "    <method name='Calculate'>"
  "      <arg type='i' name='a' direction='in'/>"
  "      <arg type='i' name='b' direction='in'/>"
  "      <arg type='i' name='result' direction='out'/>"
  "    </method>"
  "    <method name='ProcessText'>"
  "      <arg type='s' name='input' direction='in'/>"
  "      <arg type='s' name='result' direction='out'/>"
  "    </method>"
  "    <!-- 广播信号 -->"
  "    <signal name='OnCalculationDone'>"
  "      <arg type='i' name='result'/>"
  "    </signal>"
  "    <signal name='OnTextProcessed'>"
  "      <arg type='s' name='result'/>"
  "    </signal>"
  "  </interface>"
  "</node>";

// 全局D-Bus连接，用于发送广播
static GDBusConnection* g_dbus_conn = nullptr;

// 广播计算结果
static void broadcast_calculation(gint32 result) {
    if (!g_dbus_conn) return;
    
    std::cout << "📡 广播计算结果：" << result << std::endl;
    
    GError* error = nullptr;
    g_dbus_connection_emit_signal(
        g_dbus_conn,
        nullptr,  // 广播给所有客户端
        "/com/example/MyService",
        "com.example.MyService",
        "OnCalculationDone",
        g_variant_new("(i)", result),
        &error
    );
    
    if (error) {
        std::cout << "广播失败：" << error->message << std::endl;
        g_error_free(error);
    }
}

// 广播文本处理结果
static void broadcast_text_result(const std::string& result) {
    if (!g_dbus_conn) return;
    
    std::cout << "📡 广播文本结果：" << result << std::endl;
    
    GError* error = nullptr;
    g_dbus_connection_emit_signal(
        g_dbus_conn,
        nullptr,  // 广播给所有客户端
        "/com/example/MyService",
        "com.example.MyService",
        "OnTextProcessed",
        g_variant_new("(s)", result.c_str()),
        &error
    );
    
    if (error) {
        std::cout << "广播失败：" << error->message << std::endl;
        g_error_free(error);
    }
}

// 处理客户端调用的函数
static void handle_method_call(GDBusConnection*, const gchar*, const gchar*, 
                              const gchar*, const gchar* method_name,
                              GVariant* parameters, GDBusMethodInvocation* invocation,
                              gpointer) {
    
    std::cout << "收到调用：" << method_name << std::endl;
    
    if (g_strcmp0(method_name, "Calculate") == 0) {
        // 获取参数：两个整数
        gint32 a, b;
        g_variant_get(parameters, "(ii)", &a, &b);
        
        // 业务逻辑
        gint32 result = a + b;
        std::cout << "计算：" << a << " + " << b << " = " << result << std::endl;
        
        // 返回结果给调用者
        g_dbus_method_invocation_return_value(invocation, g_variant_new("(i)", result));
        
        // 广播给所有客户端
        broadcast_calculation(result);
    }
    else if (g_strcmp0(method_name, "ProcessText") == 0) {
        // 获取字符串参数
        const gchar* input;
        g_variant_get(parameters, "(&s)", &input);
        
        // 业务逻辑
        std::string result = "处理结果：" + std::string(input);
        std::cout << "处理文本：" << input << " -> " << result << std::endl;
        
        // 返回结果给调用者
        g_dbus_method_invocation_return_value(invocation, g_variant_new("(s)", result.c_str()));
        
        // 广播给所有客户端
        broadcast_text_result(result);
    }
    else {
        // 未知方法
        g_dbus_method_invocation_return_error(invocation, G_DBUS_ERROR, 
                                            G_DBUS_ERROR_UNKNOWN_METHOD, 
                                            "未知方法：%s", method_name);
    }
}

static const GDBusInterfaceVTable vtable = { handle_method_call, nullptr, nullptr };

int main() {
    std::cout << "启动 D-Bus 服务器..." << std::endl;
    
    // 连接到 D-Bus
    GError* error = nullptr;
    GDBusConnection* conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, &error);
    if (!conn) {
        std::cout << "连接失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        return 1;
    }
    
    // 保存全局连接用于广播
    g_dbus_conn = conn;
    
    // 解析接口 XML
    GDBusNodeInfo* introspection_data = g_dbus_node_info_new_for_xml(introspection_xml, &error);
    if (!introspection_data) {
        std::cout << "XML 解析失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        return 1;
    }
    
    // 注册对象（使用正确的接口信息）
    guint registration_id = g_dbus_connection_register_object(
        conn, 
        "/com/example/MyService", 
        introspection_data->interfaces[0],  // 使用接口信息
        &vtable, 
        nullptr, 
        nullptr, 
        &error
    );
    
    if (registration_id == 0) {
        std::cout << "对象注册失败：" << (error ? error->message : "未知错误") << std::endl;
        if (error) g_error_free(error);
        return 1;
    }
    
    // 注册服务名
    guint owner_id = g_bus_own_name(G_BUS_TYPE_SESSION,
                                   "com.example.MyService",
                                   G_BUS_NAME_OWNER_FLAGS_NONE,
                                   nullptr, nullptr, nullptr, nullptr, nullptr);
    
    std::cout << "服务器运行中..." << std::endl;
    std::cout << "服务名：com.example.MyService" << std::endl;
    std::cout << "对象路径：/com/example/MyService" << std::endl;
    std::cout << "支持方法：Calculate(int,int) 和 ProcessText(string)" << std::endl;
    std::cout << "广播信号：OnCalculationDone(int) 和 OnTextProcessed(string)" << std::endl;
    std::cout << "💡 每次方法调用都会广播结果给所有客户端" << std::endl;
    std::cout << "按 Ctrl+C 退出" << std::endl;
    
    // 运行事件循环
    GMainLoop* loop = g_main_loop_new(nullptr, FALSE);
    g_main_loop_run(loop);
    
    // 清理资源
    g_bus_unown_name(owner_id);
    g_dbus_connection_unregister_object(conn, registration_id);
    g_dbus_node_info_unref(introspection_data);
    g_object_unref(conn);
    g_main_loop_unref(loop);
    
    return 0;
}