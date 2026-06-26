#pragma once

#include"mprpcconfig.h"
#include"mprpcchannel.h"
#include"mprpccontroller.h"
#include"logger.h"

// mrprc框架的初始化类_单例
class MprpcApplication
{
public:
    static void Init(int argc,char **argv);
    static MprpcApplication& GetInstance();
    static MprpcConfig& GetConfig();
private:
    static MprpcConfig m_config;  // 静态成员变量访问静态成员方法
    MprpcApplication() {}
    MprpcApplication(const MprpcApplication&) = delete;
    MprpcApplication(MprpcApplication&&) = delete;
};