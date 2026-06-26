## 🎯 如何增加新的服务节点

### 1. 定义 Proto 文件

创建 `proto/order.proto`：

```protobuf
syntax = "proto3";

package order;

option cc_generic_services = true;

message CreateOrderRequest {
    string product_name = 1;
    int32 quantity = 2;
}

message CreateOrderResponse {
    int32 errcode = 1;
    string errmsg = 2;
    string order_id = 3;
}

service OrderServiceRpc {
    rpc CreateOrder(CreateOrderRequest) returns(CreateOrderResponse);
}
```

### 2. 生成代码

```bash
protoc --cpp_out=./ proto/order.proto
```

### 3. 实现服务端

创建 `example/orderservice.cc`：

```cpp
#include "order.pb.h"
#include "rpcprovider.h"
#include "mprpcapplication.h"

class OrderServiceImpl : public order::OrderServiceRpc {
public:
    void CreateOrder(google::protobuf::RpcController* controller,
                     const order::CreateOrderRequest* request,
                     order::CreateOrderResponse* response,
                     google::protobuf::Closure* done) override {
        // 业务逻辑
        response->set_errcode(0);
        response->set_errmsg("success");
        response->set_order_id("ORD-2024-001");
        done->Run();
    }
};

int main(int argc, char** argv) {
    MprpcApplication::Init(argc, argv);
    OrderServiceImpl service;
    RpcProvider provider;
    provider.NotifyService(&service);
    provider.Run();
    return 0;
}
```

### 4. 修改 CMakeLists.txt

在 `example/CMakeLists.txt` 中添加：

```cmake
add_executable(order_provider orderservice.cc ../order.pb.cc)
target_link_libraries(order_provider mprpc protobuf)
```

### 5. 编译运行

```bash
cd build
make -j4
./bin/order_provider -i ../test.conf
```

### 6. 验证服务注册

```bash
/usr/local/zookeeper/bin/zkCli.sh
ls /
# [OrderServiceRpc, FriendsServiceRpc, zookeeper]

ls /OrderServiceRpc
# [CreateOrder]

get /OrderServiceRpc/CreateOrder
# 127.0.0.1:6000
```