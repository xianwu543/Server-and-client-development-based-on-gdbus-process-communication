#pragma once
#include <string>

typedef struct _testinfo {
    bool bool_param;
    int int_param;
    double double_param;
    std::string string_param;
} TestInfo;

// 文件信息结构体
typedef struct _fileinfo {
    std::string filename;    // 文件名
    size_t file_size;       // 文件大小
    std::string file_date;  // 文件修改时间
    std::string md5_hash;   // 文件MD5值
} FileInfo;

class ITestService 
{
public:
    virtual ~ITestService() = default;
    
    // Set接口（用于设置数据）
    virtual bool SetTestBool(bool param) = 0;
    virtual bool SetTestInt(int param) = 0;
    virtual bool SetTestDouble(double param) = 0;
    virtual bool SetTestString(std::string param) = 0;
    virtual bool SetTestInfo(TestInfo param) = 0;
    
    // Get接口（用于获取数据）
    virtual bool GetTestBool() = 0;
    virtual int GetTestInt() = 0;
    virtual double GetTestDouble() = 0;
    virtual std::string GetTestString() = 0;
    virtual TestInfo GetTestInfo() = 0;
    
    // 文件传输接口
    virtual bool SendFile(const std::string& file_path) = 0;
};