#include"mprpcconfig.h"
#include<iostream>
#include<string>
// 框架代码
// 负责解析加载配置文件
void MprpcConfig::LoadConfigFile(const char *config_file)
{
    FILE *pf = fopen(config_file,"r");
    if(nullptr == pf)
    {
        std::cout<<config_file<<" is not exist! "<<std::endl;
        exit(EXIT_FAILURE);
    }
    while(!feof(pf))
    {
        char buf[512] = {0};
        fgets(buf,512,pf);


        std::string src_buf(buf);
        // 去掉换行符
        int pos = src_buf.find_last_not_of("\n\r");
        if(pos != std::string::npos)
        {
            src_buf = src_buf.substr(0,pos+1);
        }
        // 去掉空格
        int idx = src_buf.find_first_not_of(' ');
        if(idx != -1)
        {
            // 前边有空格
            src_buf = src_buf.substr(idx,src_buf.size() - idx);
        }
        idx= src_buf.find_last_not_of(' ');
        if(idx != -1)
        {
            // 后边有空格
            src_buf = src_buf.substr(0,idx+1);
        }
        // 注释
        if(src_buf[0] == '#' || src_buf.empty())
        {
            continue;
        }

        // 解析配置项
        idx = src_buf.find('=');
        if(idx == -1)
        {
            continue;  // 不合法
        }
        std::string key;
        std::string value;
        key = src_buf.substr(0,idx);
        value = src_buf.substr(idx+1,src_buf.size()-idx);
        // 去掉key前边的空格
        size_t key_end = key.find_last_not_of(' ');
        if(key_end != std::string::npos) {
            key = key.substr(0, key_end + 1);
        }
        // 去掉value开头的空格
        size_t value_start = value.find_first_not_of(' ');
        if(value_start != std::string::npos) {
            value = value.substr(value_start);
        }
        m_configMap.insert({key,value});
    }
}
// 查询配置项信息
std::string MprpcConfig::Load(const std::string &key)
{
    auto it = m_configMap.find(key);
    if(it == m_configMap.end())
    {
        return "";
    }
    return it->second;
}