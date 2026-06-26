#include<iostream>
#include"mprpcapplication.h"
#include"friend.pb.h"


int main(int argc,char **argv)
{
    // 整个程序启动之后，用mprpc框架享受rpc服务
    MprpcApplication::Init(argc,argv);
    // 演示调用远程发布的rpc方法
    fixbug::FriendsServiceRpc_Stub stub(new MprpcChannel());
    // rpc方法请求参数
    fixbug::GetFriendsListRequest request;
    request.set_usrid(3);

    // rpc方法响应
    fixbug::GetFriendsListResponse response;
    // 定义一个controller对象
    MprpcController controller;
    // 发起rpc方法调用 同步rpc调用过程
    stub.GetFriendsList(nullptr,&request,&response,nullptr);
    // RpcChannel::CallMethod  集中做rpc方法调用的参数序列化和网络发送
    // 一次rpc调用，读取调用结果(不使用rpccontroller，已经默认会调用且响应成功)
    if(controller.Failed())
    {
        std::cout<<controller.ErrorText()<<std::endl;
    }
    else
    {
        if(0 == response.result().errcode())
        {
            std::cout<<"rpc getfriendlist response: "<<std::endl;
            int size = response.friends_size();
            for(int i = 0; i < size; ++i)
            {
                std::cout<<"index:" << (i+1) << response.friends(i)<<std::endl;
            }
        }
        else
        {
            std::cout<<"rpc getfriendlist response error : "<<response.result().errmsg()<<std::endl;
        }
    }
    return 0;
}