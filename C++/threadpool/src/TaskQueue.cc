#include "TaskQueue.hpp"
// 构造函数
TaskQueue::TaskQueue()
{
    pthread_mutex_init(&m_mutex, NULL);
}
// 析构函数
TaskQueue::~TaskQueue()
{
    pthread_mutex_destroy(&m_mutex);
}
// 添加任务
void TaskQueue::addTask(Task task)
{
    pthread_mutex_lock(&m_mutex);
    m_taskQ.push(task);
    pthread_mutex_unlock(&m_mutex);
}
// 添加任务
void TaskQueue::addTask(callback f, void *arg)
{
    pthread_mutex_lock(&m_mutex);
    m_taskQ.push(Task(f,arg));
    pthread_mutex_unlock(&m_mutex);
}
// 取出一个任务
Task TaskQueue::takeTask()
{
    Task t;
    pthread_mutex_lock(&m_mutex);
    if (!m_taskQ.empty())
    {
        t = m_taskQ.front();
        m_taskQ.pop();
    }
    pthread_mutex_unlock(&m_mutex);
    return t;
}