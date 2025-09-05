#pragma once

#include "Singleton.h"
#include <queue>
#include <map>
#include <functional>
#include <thread>
#include <jsoncpp/json/json.h>
#include "CSession.h"
#include "const.h"

using FunCallBack = function<void(shared_ptr<CSession>, const short &msg_id, const string &msg_data)>;

class LogicSystem : public Singleton<LogicSystem>
{
    friend class Singleton<LogicSystem>;

public:
    ~LogicSystem();
    void PostMsgToQue(shared_ptr<LogicNode> msg);

private:
    LogicSystem();
    void RegisterCallBacks();
    void HelloWordCallBack(shared_ptr<CSession>, const short &msg_id, const string &msg_data);
    void DealMsg();

    std::queue<shared_ptr<LogicNode>> _msg_que;
    std::mutex _mutex;
    std::condition_variable _consume;
    std::thread _worker_thread;
    bool _b_stop;
    std::map<short, FunCallBack> _fun_callback;
};
