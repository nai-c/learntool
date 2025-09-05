#include <iostream>
#include <mutex>
#include <atomic>
#include <queue>
#include <thread>
using namespace std;
// 饿汉模式->定义类的时候创建单例对象  线程安全
//  定义一个单例模式的任务队列
#if 0
class TaskQueue
{
public:
    //方式二
    // TaskQueue() = delete;
    TaskQueue(const TaskQueue &t) = delete;
    TaskQueue &operator=(const TaskQueue &t) = delete;
    static TaskQueue* getInstance()
    {
        return m_taskQ;
    }
    void print()
    {
        cout<<"i am a singleton mode function"<<endl;
    }

private:
    //方式一
    TaskQueue() = default;
    // TaskQueue(const TaskQueue &t) = default;
    // TaskQueue &operator=(const TaskQueue &t) = default;
    //只能通过类名访问静态属性或者方法,只能在类外初始化
    static TaskQueue *m_taskQ;
};

TaskQueue* TaskQueue::m_taskQ = new TaskQueue;
#elif 0
// 懒汉模式 -> 什么时候使用这个单例对象,在使用的时候再去创建对应的实例 线程不安全
class TaskQueue
{
public:
    // 方式二
    //  TaskQueue() = delete;
    TaskQueue(const TaskQueue &t) = delete;
    TaskQueue &operator=(const TaskQueue &t) = delete;
    static TaskQueue *getInstance()
    {
        TaskQueue *task = m_taskQ.load();
        if (task == nullptr)
        {
            m_mutex.lock();
            task = m_taskQ.load();
            if (task == nullptr)
            {
                task = new TaskQueue;
                m_taskQ.store(task);
            }
            m_mutex.unlock();
        }
        return task;
    }
    void print()
    {
        cout << "i am a singleton mode function" << endl;
    }

private:
    // 方式一
    TaskQueue() = default;
    // TaskQueue(const TaskQueue &t) = default;
    // TaskQueue &operator=(const TaskQueue &t) = default;
    // 只能通过类名访问静态属性或者方法,只能在类外初始化
    // static TaskQueue *m_taskQ;
    static mutex m_mutex;
    static atomic<TaskQueue *> m_taskQ;
};

// TaskQueue *TaskQueue::m_taskQ = nullptr;
atomic<TaskQueue *> TaskQueue::m_taskQ;
mutex TaskQueue::m_mutex;
#else
class TaskQueue
{
public:
    // 方式二
    //  TaskQueue() = delete;
    TaskQueue(const TaskQueue &t) = delete;
    TaskQueue &operator=(const TaskQueue &t) = delete;
    static TaskQueue *getInstance()
    {
        return m_taskQ;
    }
    void print()
    {
        cout << "i am a singleton mode function" << endl;
    }

    // 判断任务队列是否为空
    bool isEmpty()
    {
        lock_guard<mutex> locker(m_mutex);
        return m_data.empty();
    }
    // 添加任务
    void addTask(int node)
    {
        lock_guard<mutex> locker(m_mutex);
        m_data.push(node);
    }
    // 删除任务
    bool popTask()
    {
        lock_guard<mutex> locker(m_mutex);
        if (m_data.empty())
        {
            return false;
        }
        m_data.pop();
        return true;
    }
    // 取出one任务
    int takeTask()
    {
        lock_guard<mutex> locker(m_mutex);
        if (m_data.empty())
            return -1;
        int data = m_data.front();
        return data;
    }

private:
    // 方式一
    TaskQueue() = default;
    // TaskQueue(const TaskQueue &t) = default;
    // TaskQueue &operator=(const TaskQueue &t) = default;
    // 只能通过类名访问静态属性或者方法,只能在类外初始化
    static TaskQueue *m_taskQ;
    // 定义任务队列
    queue<int> m_data;
    mutex m_mutex;
};

TaskQueue *TaskQueue::m_taskQ = new TaskQueue;

#endif

int main()
{
    const string color = "\033[36m";
    TaskQueue *taskQ = TaskQueue::getInstance();
    // producer
    thread t1([=]()
              {
        for (size_t i = 0; i < 10; i++){
        taskQ->addTask(i+100);
        cout<<"+++ push data:"<<i+100<<", threadID:"<<this_thread::get_id()<<endl;
        this_thread::sleep_for(chrono::milliseconds(500));
    } });

    // consumer
    thread t2([=]()
              {
        this_thread::sleep_for(chrono::milliseconds(100));
        while(!taskQ->isEmpty()){
        int num = taskQ->takeTask();

        cout<<color<<"+++ take data:"<<num<<", threadID:"<<this_thread::get_id()<<endl;
        taskQ->popTask();
        this_thread::sleep_for(chrono::milliseconds(1000));
    } });
    t1.join();
    t2.join();

    return 0;
}