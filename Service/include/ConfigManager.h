#pragma once
#include <string>
#include <fstream>
#include "../include/ITestService.h"

/**
 * @brief 简单的配置文件管理类
 */
class ConfigManager 
{
public:
    ConfigManager();
    
    // 数据操作
    TestInfo LoadData();
    void SaveData(const TestInfo& data);
    
    // XML加载
    std::string LoadDBusInterfaceXML();
    
private:
    std::string ReadFile(const std::string& file_path);
};