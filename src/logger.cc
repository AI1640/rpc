#include"logger.h"
#include<time.h>
#include<iostream>
// 设置日志级别
Logger& Logger::GetInstance()
{
    static Logger logger;
    return logger;
}
Logger::Logger()
{
    // 启动专门写日志线程
    std::thread writeLogTask([&]()
    {
        for(;;)
        {
            // 获取当天的日期，获取日志信息，写入相应的日志文件中
            time_t now = time(nullptr);
            tm *nowtm = localtime(&now);

            char file_name[128];
            sprintf(file_name,"%d-%d-%d-log.txt",nowtm->tm_year+1900,nowtm->tm_mon+1,nowtm->tm_mday);
            
            FILE *pf = fopen(file_name,"a+");
            if(pf == nullptr)
            {
                std::cout<<"logger file :" <<file_name<<" open failed!"<<std::endl;
                exit(EXIT_FAILURE);
            }
            std::string msg = m_lckQue.Pop();
            char time_buf[128] = {0};
            sprintf(time_buf,"%d:%d:%d => [%s]",
                nowtm->tm_hour,
                nowtm->tm_min,
                nowtm->tm_sec,
                (m_loglevel == INFO ? "info" : "error"));
            msg.insert(0,time_buf);
            fputs(msg.c_str(),pf);
            fclose(pf);
            // Pop一次就要打开一次？
        }
    });
    writeLogTask.detach();
}
void Logger::SetLogLevel(LogLevel level)
{
    m_loglevel = level;
}
// 写日志
void Logger::Log(std::string msg)
{
    m_lckQue.Push(msg);
}