# 简洁 D-Bus 通信项目

新手友好的 D-Bus 通信示例，专为1周完成项目设计。

## 快速开始

```bash
# 1. 安装依赖
make install-deps

# 2. 启动服务器（终端1）
make run-server

# 3. 启动客户端（终端2）
make run-client
```

## 项目结构

```
example/
├── simple_server.cpp        # 项目服务器（推荐使用）
├── simple_client.cpp        # 项目客户端（推荐使用）
├── ultra_simple_server.cpp  # 学习版本（理解概念）
├── ultra_simple_client.cpp  # 学习版本（理解概念）
├── Makefile                 # 编译脚本
└── README.md               # 说明文档
```

## 服务器功能

服务器提供两个方法：

1. **Calculate(int, int) → int**
   - 计算两个整数的和
   - 示例：Calculate(10, 20) 返回 30

2. **ProcessText(string) → string**
   - 处理文本数据
   - 示例：ProcessText("hello") 返回 "处理结果：hello"

## 修改为你的项目

### 1. 修改服务名和路径

在 `simple_server.cpp` 和 `simple_client.cpp` 中修改：

```cpp
// 改成你的项目名称
"com.example.MyService"    // 服务名
"/com/example/MyService"   // 对象路径
```

### 2. 添加你的方法

在 `simple_server.cpp` 的 `handle_method_call` 函数中添加：

```cpp
else if (g_strcmp0(method_name, "YourMethod") == 0) {
    // 获取参数
    // 你的业务逻辑
    // 返回结果
    g_dbus_method_invocation_return_value(invocation, g_variant_new("(类型)", 结果));
}
```

### 3. 在客户端调用

在 `simple_client.cpp` 中添加调用方法：

```cpp
// 调用你的方法
GVariant* result = g_dbus_connection_call_sync(
    conn, "服务名", "/路径", "接口名", "方法名", 
    g_variant_new("(参数类型)", 参数), 
    nullptr, G_DBUS_CALL_FLAGS_NONE, 5000, nullptr, nullptr
);
```

## D-Bus 基本概念

- **服务名**：com.example.MyService（类似网址）
- **对象路径**：/com/example/MyService（类似文件路径）
- **方法**：Calculate、ProcessText（类似函数）
- **参数类型**：i=整数，s=字符串

## 调试技巧

```bash
# 监控 D-Bus 消息
dbus-monitor --session

# 手动调用方法
dbus-send --session --dest=com.example.MyService --print-reply /com/example/MyService com.example.MyService.Calculate int32:10 int32:20

# 查看所有服务
dbus-send --session --dest=org.freedesktop.DBus --print-reply / org.freedesktop.DBus.ListNames
```

## 常见问题

**Q: 客户端连接失败？**
A: 确保服务器先启动，且服务名正确。

**Q: 如何传递复杂数据？**
A: 使用 GVariant 支持的类型，如 a=数组，(...)=结构体。

**Q: 如何处理异步调用？**
A: 使用 `g_dbus_connection_call()` 而不是 `call_sync()`。

## 下一步

1. 先跑通示例，理解基本流程
2. 修改方法名和参数，适配你的需求
3. 添加错误处理和日志
4. 测试和优化

就这么简单！适合新手快速上手的 D-Bus 项目模板。