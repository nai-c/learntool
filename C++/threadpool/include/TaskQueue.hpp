#pragma once
#include <queue>
#include <mutex>

using callback = void (*)(void *arg);
// /任务结构体
struct Task
{
    Task()
    {
        function = nullptr;
        arg = nullptr;
    }
    Task(callback f,void * a) : function(f), arg(a)
    {
    }
    callback function;
    void *arg;
};

class TaskQueue
{
public:
    //构造函数
    TaskQueue();
    //析构函数
    ~TaskQueue();
    //添加任务
    void addTask(Task task);
    //添加任务
    void addTask(callback f, void *arg);
    //取出一个任务
    Task takeTask();
    //获取当前任务的个数
    inline size_t taskNumber(){return m_taskQ.size();}
private:
    pthread_mutex_t m_mutex;
    std::queue<Task> m_taskQ;

};






















