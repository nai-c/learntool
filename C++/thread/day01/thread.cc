#include <iostream>
#include <thread>
using namespace std;

void thead_work1(std::string str)
{
    std::cout << "str is " << str << std::endl;
}

class background_task
{
public:
    void operator()(std::string str)
    {
        std::cout << "str is " << str << std::endl;
    }
};
string hellostr = "hellostr";

struct func
{
    int &_i;
    func(int &i) : _i(i) {}
    void operator()()
    {
        for (int i = 0; i < 3; i++)
        {
            _i = i;
            std::cout << "_i is " << _i << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
};
void oops()
{
    int some_local_state = 0;
    func myfunc(some_local_state);
    std::thread functhread(myfunc);
    // 隐患，访问局部变量，局部变量可能会随着}结束而回收或随着主线程退出而回收
    functhread.detach();
}

void use_join() {
    int some_local_state = 0;
    func myfunc(some_local_state);
    std::thread functhread(myfunc);
    functhread.join();
}

void catch_exception() {
    int some_local_state = 0;
    func myfunc(some_local_state);
    std::thread  functhread{ myfunc };
    try {
        //本线程做一些事情,可能引发崩溃
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }catch (std::exception& e) {
        functhread.join();
        throw;
    }
    functhread.join();
}

class thread_guard {
private:
    std::thread& _t;
public:
    explicit thread_guard(std::thread& t):_t(t){}
    ~thread_guard() {
        //join只能调用一次
        if (_t.joinable()) {
            _t.join();
        }
    }
    thread_guard(thread_guard const&) = delete;
    thread_guard& operator=(thread_guard const&) = delete;
};

void auto_guard() {
    int some_local_state = 0;
    func my_func(some_local_state);
    std::thread  t(my_func);
    thread_guard g(t);
    //本线程做一些事情
    std::cout << "auto guard finished " << std::endl;
}

int main(int argc, char const *argv[])
{
    // 1 通过()初始化并启动一个线程
    std::thread t1(thead_work1, "hellostr");
    t1.join();

    std::thread t2{background_task(), "test"};
    t2.join();

    std::thread t4([](std::string str)
                   { std::cout << "str is " << str << std::endl; }, hellostr);
    t4.join();

    // // detach 注意事项
    // oops();
    // // 防止主线程退出过快，需要停顿一下，让子线程跑起来detach
    // std::this_thread::sleep_for(std::chrono::seconds(1));

    use_join();

    catch_exception();

    auto_guard();

    return 0;
}
