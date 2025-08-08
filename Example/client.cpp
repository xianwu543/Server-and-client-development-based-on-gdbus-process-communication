// 简洁实用的 D-Bus 客户端 - 适合项目开发(支持广播)
#include <iostream>
#include <gio/gio.h>
#include <unistd.h>

class SimpleDBusClient {
private:
    GDBusConnection* conn;
    guint signal_subscription_id;
    
public:
    SimpleDBusClient() : signal_subscription_id(0) {
        // 连接到 D-Bus
        conn = g_bus_get_sync(G_BUS_TYPE_SESSION, nullptr, nullptr);
        if (conn) {
            std::cout << "客户端连接成功" << std::endl;
            // 订阅广播信号
            subscribeToSignals();
        }
    }
    
    ~SimpleDBusClient() {
        if (signal_subscription_id > 0) {
            g_dbus_connection_signal_unsubscribe(conn, signal_subscription_id);
        }
        if (conn) g_object_unref(conn);
    }
    
    // 调用计算方法
    int calculate(int a, int b) {
        if (!conn) return 0;
        
        std::cout << "调用 Calculate(" << a << ", " << b << ")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.example.MyService",    // 服务名
            "/com/example/MyService",   // 对象路径
            "com.example.MyService",    // 接口名（这里用服务名）
            "Calculate",                // 方法名
            g_variant_new("(ii)", a, b), // 参数
            nullptr, G_DBUS_CALL_FLAGS_NONE, 5000, nullptr, nullptr
        );
        
        if (!result) {
            std::cout << "调用失败" << std::endl;
            return 0;
        }
        
        gint32 answer;
        g_variant_get(result, "(i)", &answer);
        g_variant_unref(result);
        
        std::cout << "服务器返回：" << answer << std::endl;
        return answer;
    }
    
    // 调用文本处理方法
    std::string processText(const std::string& text) {
        if (!conn) return "";
        
        std::cout << "调用 ProcessText(\"" << text << "\")" << std::endl;
        
        GVariant* result = g_dbus_connection_call_sync(
            conn,
            "com.example.MyService",
            "/com/example/MyService", 
            "com.example.MyService",
            "ProcessText",
            g_variant_new("(s)", text.c_str()),
            nullptr, G_DBUS_CALL_FLAGS_NONE, 5000, nullptr, nullptr
        );
        
        if (!result) {
            std::cout << "调用失败" << std::endl;
            return "";
        }
        
        const gchar* answer;
        g_variant_get(result, "(&s)", &answer);
        std::string ret(answer);
        g_variant_unref(result);
        
        std::cout << "服务器返回：" << ret << std::endl;
        return ret;
    }

private:
    // 订阅广播信号
    void subscribeToSignals() {
        if (!conn) return;
        
        std::cout << "📡 订阅广播信号..." << std::endl;
        
        signal_subscription_id = g_dbus_connection_signal_subscribe(
            conn,
            "com.example.MyService",
            "com.example.MyService", 
            nullptr,  // 订阅所有信号
            "/com/example/MyService",
            nullptr,
            G_DBUS_SIGNAL_FLAGS_NONE,
            onSignalReceived,
            this,
            nullptr
        );
        
        if (signal_subscription_id > 0) {
            std::cout << "✅ 信号订阅成功！" << std::endl;
        }
    }
    
    // 处理接收到的广播信号
    static void onSignalReceived(GDBusConnection* connection,
                                const gchar* sender_name,
                                const gchar* object_path,
                                const gchar* interface_name,
                                const gchar* signal_name,
                                GVariant* parameters,
                                gpointer user_data) {
        
        std::cout << "📨 收到广播信号：" << signal_name << std::endl;
        
        if (g_strcmp0(signal_name, "OnCalculationDone") == 0) {
            gint32 result;
            g_variant_get(parameters, "(i)", &result);
            std::cout << "🔔 有客户端进行了计算，结果：" << result << std::endl;
        }
        else if (g_strcmp0(signal_name, "OnTextProcessed") == 0) {
            const gchar* result;
            g_variant_get(parameters, "(&s)", &result);
            std::cout << "🔔 有客户端处理了文本，结果：" << result << std::endl;
        }
    }
};

int main() {
    std::cout << "启动客户端(支持广播监听)..." << std::endl;
    
    SimpleDBusClient client;
    
    // 测试计算功能
    std::cout << "\n=== 测试计算功能 ===" << std::endl;
    client.calculate(10, 20);
    
    // 等待一下，让广播信号被处理
    for (int i = 0; i < 10; i++) {
        g_main_context_iteration(nullptr, FALSE);
        usleep(10000);
    }
    
    client.calculate(100, 50);
    
    // 等待广播信号
    for (int i = 0; i < 10; i++) {
        g_main_context_iteration(nullptr, FALSE);
        usleep(10000);
    }
    
    // 测试文本处理功能
    std::cout << "\n=== 测试文本处理 ===" << std::endl;
    client.processText("Hello D-Bus");
    
    // 等待广播信号
    for (int i = 0; i < 10; i++) {
        g_main_context_iteration(nullptr, FALSE);
        usleep(10000);
    }
    
    client.processText("项目测试");
    
    // 等待最后的广播信号
    for (int i = 0; i < 10; i++) {
        g_main_context_iteration(nullptr, FALSE);
        usleep(10000);
    }
    
    std::cout << "\n基础测试完成！进入广播监听模式..." << std::endl;
    std::cout << "💡 现在可以在另一个终端运行另一个客户端来观察广播效果" << std::endl;
    std::cout << "按 Ctrl+C 退出" << std::endl;
    
    // 进入事件循环，持续监听广播
    GMainLoop* loop = g_main_loop_new(nullptr, FALSE);
    g_main_loop_run(loop);
    g_main_loop_unref(loop);
    
    return 0;
}