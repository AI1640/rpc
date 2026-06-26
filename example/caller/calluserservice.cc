#include<iostream>
#include"mprpcapplication.h"
#include"user.pb.h"
#include"mprpcchannel.h"

int main(int argc,char **argv)
{
    // 整个程序启动之后，用mprpc框架享受rpc服务
    MprpcApplication::Init(argc,argv);
    // 演示调用远程发布的rpc方法
    fixbug::UsrServiceRpc_Stub stub(new MprpcChannel());
    // rpc方法请求参数
    fixbug::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");
    // rpc方法响应
    fixbug::LoginResponse response;
    // 发起rpc方法调用 同步rpc调用过程
    stub.Login(nullptr,&request,&response,nullptr);
    // stub.Login();  // RpcChannel::CallMethod  集中做rpc方法调用的参数序列化和网络发送
    // 一次rpc调用，读取调用结果
    if(0 == response.result().errcode())
    {
        std::cout<<"rpc login response: "<<response.success()<<std::endl;
    }
    else
    {
        std::cout<<"rpc Login response error : "<<response.result().errmsg()<<std::endl;
    }

    // 演示调用远程发布的rpc方法  register
    // rpc方法请求参数
    fixbug::RegisterRequest req;
    req.set_id(2026);
    req.set_name("zhang san");
    req.set_pwd("123456");
    // rpc方法响应
    fixbug::RegisterResponse resp;
    // 发起rpc方法调用 同步rpc调用过程
    stub.Rgiester(nullptr,&req,&resp,nullptr);
    // stub.Login();  // RpcChannel::CallMethod  集中做rpc方法调用的参数序列化和网络发送
    // 一次rpc调用，读取调用结果
    if(0 == resp.result().errcode())
    {
        std::cout<<"rpc register response: "<<resp.success()<<std::endl;
    }
    else
    {
        std::cout<<"rpc register response error : "<<resp.result().errmsg()<<std::endl;
    }
    return 0;
}