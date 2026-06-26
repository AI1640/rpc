#include"rpcprovider.h"
#include"mprpcapplication.h"
#include"rpcheader.pb.h"
#include"zookeeperutil.h"
/*
servicename  -->  service描述
                 --> service* 记录服务对象
                    -->  method_name  --> method 方法
*/

 // 框架提供给外部使用的，可以发布rpc方法的函数接口
void RpcProvider::NotifyService(google::protobuf::Service *service) 
{
    ServiceInfo service_info;
    // 获取服务的描述
    const google::protobuf::ServiceDescriptor *pserviceDesc = service->GetDescriptor();
    // 获取服务对象service的名字
    std::string service_name = pserviceDesc->name();
    // 获取服务对象service方法数量
    int methodCnt = pserviceDesc->method_count();

    // std::cout<<"service name : "<<service_name<<std::endl;
    LOG_INFO("service_name:%s",service_name.c_str());
    for(int i = 0; i < methodCnt; ++i)
    {
        // 获取服务对象指向下标的方法描述（抽象描述）
        const google::protobuf::MethodDescriptor* pmethodDesc = pserviceDesc->method(i);
        std::string method_name = pmethodDesc->name();
        service_info.m_methodMap.insert({method_name,pmethodDesc});

        // std::cout<<"method name : "<<method_name<<std::endl;
        LOG_INFO("method_name:%s",method_name.c_str());
    }
    service_info.m_service = service;
    m_serviceMap.insert({service_name,service_info});
}
// 启动rpc服务节点，开始提供rpc远程网络调用
void RpcProvider::Run() 
{
    std::string ip = MprpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    uint16_t port = atoi(MprpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());
    muduo::net::InetAddress address(ip,port);

    // 创建TcpServer对象
    muduo::net::TcpServer server(&m_eventLoop, address, "RpcProvider");
    
    // 绑定连接回调和消息读写回调
    server.setConnectionCallback(std::bind(&RpcProvider::OnConnection,this,std::placeholders::_1));
    server.setMessageCallback(std::bind(&RpcProvider::OnMessage,this,std::placeholders::_1,
                    std::placeholders::_2,std::placeholders::_3));

    // 设置muduo库的线程数量
    server.setThreadNum(4);

    // 把当前rpc节点上要发布的服务全部注册到zk上面，让rpc client可以从zk上发现服务
    // session timeout   30s     zkclient 网络I/O线程  1/3 * timeout 时间发送ping消息
    ZkClient zkCli;
    LOG_INFO("ready to start xkClient");
    zkCli.Start();
    LOG_INFO("start zkClient Success!");
    // service_name为永久性节点    method_name为临时性节点
    for (auto &sp : m_serviceMap) 
    {
        // /service_name   /UserServiceRpc
        std::string service_path = "/" + sp.first;
        zkCli.Create(service_path.c_str(), nullptr, 0);  // 永久节点
        for (auto &mp : sp.second.m_methodMap)
        {
            // /service_name/method_name   /UserServiceRpc/Login 存储当前这个rpc服务节点主机的ip和port
            std::string method_path = service_path + "/" + mp.first;
            char method_path_data[128] = {0};
            sprintf(method_path_data, "%s:%d", ip.c_str(), port);
            // ZOO_EPHEMERAL表示znode是一个临时性节点
            zkCli.Create(method_path.c_str(), method_path_data, strlen(method_path_data), ZOO_EPHEMERAL);  // 临时节点，防止服务突然挂掉
        }
    }

    std::cout<<"RPCProvider start service at ip: "<<ip<<" port: "<<port<<std::endl;
    // 启动网络服务
    server.start();
    m_eventLoop.loop();
}

// 新的socket连接
void RpcProvider::OnConnection(const muduo::net::TcpConnectionPtr& conn)
{
    if(!conn->connected())
    {
        conn->shutdown();
    }
}

/*
在框架内部，rpcprovider和rpcconsumer协商好通信之间的protobuf数据类型
*/

// 已建立连接用户的读写时间回调,如果远端有一个rpc请求，会响应
void RpcProvider::OnMessage(const muduo::net::TcpConnectionPtr& conn, 
                            muduo::net::Buffer* buffer, 
                            muduo::Timestamp)
{
    // 网络接受的rpc调用请求的字节流 name para
    std::string recv_buf = buffer->retrieveAllAsString();

    // 从字符流中读取前4个字节  header_size
    uint32_t header_size = 0;
    recv_buf.copy((char*)&header_size,4,0);

    // 根据header_size 读取数据头的原始字符流
    std::string rpc_head_str = recv_buf.substr(4,header_size);
    // 反序列化数据，得到rpc请求的详细信息
    mprpc::RpcHeader rpcHeader;
    std::string service_name;
    std::string method_name;
    uint32_t args_size;    // 参数长度
    if(rpcHeader.ParseFromString(rpc_head_str))
    {
        // 数据头反序列成功
        service_name = rpcHeader.service_name();
        method_name = rpcHeader.method_name();
        args_size = rpcHeader.args_size();
    }
    else
    {
        // 反序列化失败 记录日志
        // std::cout<<"rpc_head:" << rpc_head_str <<"parse failed!"<<std::endl;
        LOG_ERR("rpc_head:%s,parse failed!",rpc_head_str.c_str());
        return;
    }
    // 获得rpc方法参数的字符流数据
    std::string args_str = recv_buf.substr(4+header_size,args_size);

    // 打印调试信息
    std::cout<<"===================================="<<std::endl;
    std::cout<<"Header_size : "<<header_size<<std::endl;
    std::cout<<"rpc_head_str : "<<rpc_head_str<<std::endl;
    std::cout<<"service_name : "<<service_name<<std::endl;
    std::cout<<"method_name : "<<method_name<<std::endl;
    std::cout<<"args_str : "<<args_str<<std::endl;
    std::cout<<"===================================="<<std::endl;

    // 获取service对象和Method对象
    auto it = m_serviceMap.find(service_name);
    if(it == m_serviceMap.end())
    {
        // std::cout<<service_name<<" is not exist!"<<std::endl;
        LOG_ERR("%s,is not exist!",service_name.c_str());
        return;
    }
    
    auto mit = it->second.m_methodMap.find(method_name);
    if(mit == it->second.m_methodMap.end())
    {
        std::cout<<service_name<<":"<<method_name<<"is not exist! "<<std::endl;
        return;
    }

    google::protobuf::Service *service = it->second.m_service;   // 获取service对象 new UserService()
    const google::protobuf::MethodDescriptor *method = mit->second;  // 获取method对象   Login()

    // 生成rpc方法调用和请求request和response参数
    google::protobuf::Message *request = service->GetRequestPrototype(method).New();
    if(!request->ParseFromString(args_str))
    {
        std::cout<<"request parse error,content: "<< args_str<<std::endl;
        return;
    }
    google::protobuf::Message *response = service->GetResponsePrototype(method).New();

    // 给下面method方法的调用，绑定一个closure回调函数
    google::protobuf::Closure *done = google::protobuf::NewCallback<RpcProvider,
                                                                    const muduo::net::TcpConnectionPtr&,
                                                                     google::protobuf::Message*>
            (this,&RpcProvider::SendResponse, conn, response);

    // 在框架上根据远端rpc请求，调用当前rpc节点上发布的方法
    service->CallMethod(method,nullptr,request,response,done);
}

// Closure的回调操作，用于序列化rpc的响应
 void RpcProvider::SendResponse(const muduo::net::TcpConnectionPtr& conn,google::protobuf::Message* response)
 {
    std::string response_str;
    if(response->SerializeToString(&response_str))  // reponse进行序列化
    {
        // 序列化成功，通过网络将rpc方法执行结果发送给rpc调用发
        conn->send(response_str);
    }
    else
    {
        std::cout<<"serialize reponse_str error!"<<std::endl;
    }
    conn->shutdown();
 }