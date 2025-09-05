#include "MysqlConn.hpp"
#include <queue>
#include <mutex>
#include <condition_variable>
#include <jsoncpp/json/json.h>
#include <fstream>
#include <thread>
using namespace Json;
class ConnectionPool
{
public:
    static ConnectionPool *getConnectionPool()
    {
        static ConnectionPool pool;
        return &pool;
    }
    
    shared_ptr<MysqlConn> getConnection()
    {
        unique_lock<mutex> locker(m_mutex);
        while(m_connectionQ.empty())
        {
            if(cv_status::timeout == m_cond.wait_for(locker,chrono::milliseconds(m_timeout)))
            {
                if(m_connectionQ.empty())
                {
                    continue;
                }
            }
        }
        shared_ptr<MysqlConn> connptr(m_connectionQ.front(),[this](MysqlConn*conn){
            lock_guard<mutex> locker(m_mutex);
            conn->refreshAliveTime();
            m_connectionQ.push(conn);
        });
        m_connectionQ.pop();
        m_cond.notify_all();
        return connptr;
    }
    ~ConnectionPool()
    {
        while (!m_connectionQ.empty())
        {
            MysqlConn *conn = m_connectionQ.front();
            m_connectionQ.pop();
            delete conn;
        }
    }



    ConnectionPool(const ConnectionPool &obj) = delete;
    ConnectionPool &operator=(const ConnectionPool &obj) = delete;
private:
    ConnectionPool()
    {
        // 加载配置文件
        if (!parseJsonFile())
        {
            return;
        }
        for (int i = 0; i < m_minSize; i++)
        {
            addConnection();
        }

        thread producer(&ConnectionPool::produceConnection, this);
        thread recycle(&ConnectionPool::recycleConnection, this);
        producer.detach();
        recycle.detach();
    }
    bool parseJsonFile()
    {
        ifstream ifs("dbconfig.json");
        Reader rd;
        Value root;
        rd.parse(ifs, root);
        if (root.isObject())
        {
            m_ip = root["ip"].asString();
            m_port = root["port"].asInt();
            m_user = root["userName"].asString();
            m_passwd = root["password"].asString();
            m_dbName = root["dbName"].asString();
            m_minSize = root["minSize"].asInt();
            m_maxSize = root["maxSize"].asInt();
            m_maxIdleTime = root["maxIdleTime"].asInt();
            m_timeout = root["timeout"].asInt();
            return true;
        }
        return false;
    }
    void produceConnection()
    {
        while (true)
        {
            unique_lock<mutex> locker(m_mutex);
            while (m_connectionQ.size() >= m_minSize)
            {
                m_cond.wait(locker);
            }
            addConnection();
            m_cond.notify_all();
        }
    }
    void recycleConnection()
    {
        while (true)
        {
            this_thread::sleep_for(chrono::milliseconds(500));
            lock_guard<mutex> locker(m_mutex);
            while (m_connectionQ.size()>m_minSize)
            {
                MysqlConn* conn = m_connectionQ.front();
                if( conn->getAliveTime()>= m_maxIdleTime)
                {
                    m_connectionQ.pop();
                    delete conn;
                }
                else
                {
                    break;
                }
            }
            
        }
        
    }
    void addConnection()
    {
        MysqlConn *conn = new MysqlConn;
        conn->connect(m_user, m_passwd, m_dbName, m_ip, m_port);
        conn->refreshAliveTime();
        m_connectionQ.push(conn);
    }

private:
    string m_ip;
    string m_user;
    string m_passwd;
    string m_dbName;
    unsigned short m_port;
    int m_minSize;
    int m_maxSize;
    int m_timeout;
    int m_maxIdleTime;
    queue<MysqlConn *> m_connectionQ;
    mutex m_mutex;
    condition_variable m_cond;
};
