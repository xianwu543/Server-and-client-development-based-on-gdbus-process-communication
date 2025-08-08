#pragma once
#include "ITestService.h"

class ITestListener 
{
public:
    virtual ~ITestListener() = default;
    
    // 广播接口（用于数据变更通知）
    virtual void OnTestBoolChanged(bool param) = 0;
    virtual void OnTestIntChanged(int param) = 0;
    virtual void OnTestDoubleChanged(double param) = 0;
    virtual void OnTestStringChanged(std::string param) = 0;
    virtual void OnTestInfoChanged(TestInfo param) = 0;
};