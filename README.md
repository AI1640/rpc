# MPRPC - 轻量级 RPC 框架

MPRPC 是一个基于 **muduo** 网络库和 **ZooKeeper** 的轻量级 C++ RPC 框架，支持服务注册发现和 Protobuf 序列化。

## ✨ 特性

- ✅ **基于 Protobuf**：使用 Google Protobuf 定义服务接口和数据结构
- ✅ **服务注册与发现**：基于 ZooKeeper 实现服务的自动注册和发现
- ✅ **高性能网络**：基于 muduo 网络库，支持高并发
- ✅ **同步调用**：支持同步 RPC 调用
- ✅ **易扩展**：通过 Proto 文件轻松添加新服务

## 📋 环境要求

- Linux (Ubuntu 18.04+)
- GCC 7.0+ / Clang
- CMake 3.10+
- Protobuf 3.6+
- muduo 网络库
- ZooKeeper 3.4.x

## 🚀 快速开始

### 1. 安装依赖

```bash
# 安装 Protobuf
sudo apt-get update
sudo apt-get install -y protobuf-compiler libprotobuf-dev

# 安装 muduo 网络库（方式一：使用 apt 安装）
sudo apt-get install -y libmuduo-dev
```

```bash
# 方式二：从源码编译 muduo
# git clone https://github.com/chenshuo/muduo.git
# cd muduo
# ./build.sh
# sudo ./build.sh install
# cd ..
```

```bash
# 下载并安装 ZooKeeper
wget https://archive.apache.org/dist/zookeeper/zookeeper-3.4.10/zookeeper-3.4.10.tar.gz
tar -zxvf zookeeper-3.4.10.tar.gz
sudo mv zookeeper-3.4.10 /usr/local/zookeeper

# 配置 ZooKeeper
cd /usr/local/zookeeper/conf
sudo cp zoo_sample.cfg zoo.cfg
sudo mkdir -p /tmp/zookeeper
sudo chown -R $USER:$USER /tmp/zookeeper

# 启动 ZooKeeper
/usr/local/zookeeper/bin/zkServer.sh start

# 验证 ZooKeeper 是否启动成功
/usr/local/zookeeper/bin/zkServer.sh status
```

### 2. 编译项目

```bash
# 克隆代码
git clone https://github.com/yourname/rpc.git
cd rpc

# 编译
mkdir build && cd build
cmake ..
make -j$(nproc)

# 查看生成的文件
ls ../bin/
```

### 3. 运行示例

#### 3.1 创建配置文件

在项目根目录创建 `test.conf`：

```conf
# RPC 服务端配置
rpcserverip = 127.0.0.1
rpcserverport = 6000

# ZooKeeper 配置
zookeeperip = 127.0.0.1
zookeeperport = 2181
```

#### 3.2 启动服务端

```bash
cd ../bin
./provider -i ../test.conf
```

#### 3.3 启动客户端

打开新终端：

```bash
cd /path/to/rpc/bin
./consumer -i ../test.conf
```
