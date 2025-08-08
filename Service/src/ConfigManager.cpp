#include "../include/ConfigManager.h"
#include <sstream>
#include <iostream>

ConfigManager::ConfigManager() {
}

TestInfo ConfigManager::LoadData() {
    TestInfo data;
    // 设置默认值
    data.bool_param = false;
    data.int_param = 0;
    data.double_param = 0.0;
    data.string_param = "";
    
    std::string content = ReadFile("/home/zxw/project/Service/config/data.json");
    if (content.empty()) {
        std::cout << "配置文件不存在，使用默认值" << std::endl;
        return data;
    }
    
    // 简单解析JSON（先查找test_data节点，再解析字段）
    try {
        // 查找test_data节点
        size_t test_data_pos = content.find("\"test_data\":");
        if (test_data_pos == std::string::npos) {
            std::cout << "配置文件格式错误：未找到test_data节点" << std::endl;
            return data;
        }
        
        // 在test_data节点内查找字段
        std::string test_data_content = content.substr(test_data_pos);
        
        if (test_data_content.find("\"bool_param\": true") != std::string::npos) {
            data.bool_param = true;
        }
        
        size_t pos = test_data_content.find("\"int_param\":");
        if (pos != std::string::npos) {
            pos = test_data_content.find(":", pos);
            if (pos != std::string::npos) {
                pos++; // 跳过冒号
                // 跳过可能的空格
                while (pos < test_data_content.length() && (test_data_content[pos] == ' ' || test_data_content[pos] == '\t')) {
                    pos++;
                }
                size_t end = test_data_content.find_first_of(",}", pos);
                if (end != std::string::npos) {
                    std::string int_str = test_data_content.substr(pos, end - pos);
                    // 去除前后空格和换行符
                    size_t start = int_str.find_first_not_of(" \t\n\r");
                    size_t finish = int_str.find_last_not_of(" \t\n\r");
                    if (start != std::string::npos && finish != std::string::npos) {
                        int_str = int_str.substr(start, finish - start + 1);
                    }
                    if (!int_str.empty()) {
                        data.int_param = std::stoi(int_str);
                    }
                }
            }
        }
        
        pos = test_data_content.find("\"double_param\":");
        if (pos != std::string::npos) {
            pos = test_data_content.find(":", pos);
            if (pos != std::string::npos) {
                pos++; // 跳过冒号
                // 跳过可能的空格
                while (pos < test_data_content.length() && (test_data_content[pos] == ' ' || test_data_content[pos] == '\t')) {
                    pos++;
                }
                size_t end = test_data_content.find_first_of(",}", pos);
                if (end != std::string::npos) {
                    std::string double_str = test_data_content.substr(pos, end - pos);
                    // 去除前后空格和换行符
                    size_t start = double_str.find_first_not_of(" \t\n\r");
                    size_t finish = double_str.find_last_not_of(" \t\n\r");
                    if (start != std::string::npos && finish != std::string::npos) {
                        double_str = double_str.substr(start, finish - start + 1);
                    }
                    if (!double_str.empty()) {
                        data.double_param = std::stod(double_str);
                    }
                }
            }
        }
        
        pos = test_data_content.find("\"string_param\":");
        if (pos != std::string::npos) {
            pos = test_data_content.find(":", pos);
            if (pos != std::string::npos) {
                pos++; // 跳过冒号
                // 跳过空格
                while (pos < test_data_content.length() && (test_data_content[pos] == ' ' || test_data_content[pos] == '\t')) {
                    pos++;
                }
                // 检查是否是字符串（以引号开始）
                if (pos < test_data_content.length() && test_data_content[pos] == '"') {
                    pos++; // 跳过开始引号
                    size_t end = test_data_content.find("\"", pos);
                    if (end != std::string::npos) {
                        data.string_param = test_data_content.substr(pos, end - pos);
                    }
                }
            }
        }
        
        std::cout << "配置数据加载成功" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "配置文件解析失败：" << e.what() << "，使用默认值" << std::endl;
    } catch (...) {
        std::cout << "配置文件解析失败：未知错误，使用默认值" << std::endl;
    }
    
    return data;
}

void ConfigManager::SaveData(const TestInfo& data) {
    std::ostringstream json;
    json << "{\n    \"test_data\": {\n";
    json << "        \"bool_param\": " << (data.bool_param ? "true" : "false") << ",\n";
    json << "        \"int_param\": " << data.int_param << ",\n";
    json << "        \"double_param\": " << data.double_param << ",\n";
    json << "        \"string_param\": \"" << data.string_param << "\"\n";
    json << "    }\n}";
    
    std::ofstream file("/home/zxw/project/Service/config/data.json");
    if (file.is_open()) {
        file << json.str();
        file.close();
        std::cout << "配置已保存" << std::endl;
    }
}

std::string ConfigManager::LoadDBusInterfaceXML() {
    std::string xml = ReadFile("/home/zxw/project/Service/config/dbus_interface.xml");
    if (xml.empty()) {
        std::cout << "无法加载XML配置，使用默认配置" << std::endl;
        return "<node><interface name='com.cvte.TestService'></interface></node>";
    }
    std::cout << "D-Bus接口XML已从配置文件加载" << std::endl;
    return xml;
}

std::string ConfigManager::ReadFile(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cout << "无法打开配置文件: " << file_path << std::endl;
        return "";
    }
    
    std::ostringstream content;
    content << file.rdbuf();
    file.close();
    
    std::string result = content.str();
    if (result.empty()) {
        std::cout << "配置文件为空: " << file_path << std::endl;
    } else {
        std::cout << "配置文件读取成功: " << file_path << " (大小: " << result.length() << " 字节)" << std::endl;
    }
    
    return result;
}