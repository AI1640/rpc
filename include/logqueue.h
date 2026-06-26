#pragma once
#include<queue>
#include<thread>
#include<mutex>
#include<condition_variable>

// 异步写日志队列
// 模板文件实现在头文件中
template<typename T>
class LogQueue
{
public:
    // 多个线程都在写日志
    void Push(const T&data)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_queue.push(data);
        m_convariable.notify_one();
    }
    // 一个线程读日志，写日志文件
    T Pop()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        while(m_queue.empty())
        {
            m_convariable.wait(lock); // 等待不空通知
        }
        T data = m_queue.front();
        m_queue.pop();
        return data;
    }
private:
    std::queue<T> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_convariable;
};