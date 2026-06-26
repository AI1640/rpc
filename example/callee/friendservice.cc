// 提供rpc远程服务，由service继承而来
#include<iostream>
#include<string>
#include"friend.pb.h"
#include"mprpcapplication.h"
#include"rpcprovider.h"
#include<vector>
#include"logger.h"

class FriendService : public fixbug:: FriendsServiceRpc
{
public:
    std::vector<std::string> GetFriendList(uint32_t)
    {
        std::cout<<"do local GetFriendList service!"<<std::endl;
        std::vector<std::string> vec;
        vec.push_back("gao yuan");
        vec.push_back("ren zhen");
        vec.push_back("hao nan");
        return vec;
    }

    void GetFriendsList(::google::protobuf::RpcController* controller,
                       const ::fixbug::GetFriendsListRequest* request,
                       ::fixbug::GetFriendsListResponse* response,
                       ::google::protobuf::Closure* done)
    {
        // 框架给业务上传了请求参数Request，业务获取相应数据做本地业务
        uint32_t userid = request->usrid();

        // 本地业务
        std::vector<std::string> friendlist_result = GetFriendList(userid);

        // 把响应写入对象
        fixbug::ResultCode *code = response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        for(std::string& name : friendlist_result)
        {
            std::string *p = response->add_friends();  
            *p = name;
        }

        // 执行回调操作  执行响应消息的序列化和网络发送 （框架完成）
        done->Run();
    }
};

int main(int argc,char **argv)
{
    // setenv("ZOO_LOG_LEVEL", "0", 1);
    // setenv("ZOO_LOG_DIR", "/dev/null", 1);
    // LOG_INFO("first log message!");
    // LOG_ERR("%s:%s:%d",__FILE__,__FUNCTION__,__LINE__);
    // 调用框架的初始化操作
    MprpcApplication::Init(argc,argv);

    // 把UserService对象发布在rpc节点上，rpovider是一个rpc网络服务对象
    RpcProvider provider;
    provider.NotifyService(new FriendService());
    // 启动rpc服务发布节点 Run() 之后 进程进入阻塞状态 等待远程rpc调用请求
    provider.Run();
    return 0;
}

