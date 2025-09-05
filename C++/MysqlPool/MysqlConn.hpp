#pragma once
#include <iostream>
#include <string>
#include <mysql/mysql.h>
#include <chrono>
using namespace std;
using namespace chrono;
class MysqlConn
{
public:
    // 初始化数据库连接
    MysqlConn()
    {
        m_conn = mysql_init(nullptr);
        mysql_set_character_set(m_conn, "utf8");
    }
    // 释放数据库连接
    ~MysqlConn()
    {
        if (m_conn != nullptr)
        {
            mysql_close(m_conn);
        }
        freeResult();
    }
    // 连接数据库
    bool connect(string user, string passwd, string dbName, string ip, unsigned short port = 3306)
    {
        MYSQL *ptr = mysql_real_connect(m_conn, ip.c_str(), user.c_str(), passwd.c_str(), dbName.c_str(), port, nullptr, 0);
        return ptr != nullptr;
    }
    // 更新数据库: insert, update,delete
    bool update(string sql)
    {
        if (mysql_query(m_conn, sql.c_str()))
            return false;
        return true;
    }
    // 查询数据库
    bool query(string sql)
    {
        freeResult();
        if (mysql_query(m_conn, sql.c_str()))
            return false;
        m_result =  mysql_store_result(m_conn);
        return true;
    }
    // 遍历查询得到的结果集
    bool next()
    {
        if(m_result != nullptr)
        {
            m_row = mysql_fetch_row(m_result);
            if(m_row!=nullptr)
            {
                return true;
            }
        }
        return false;
    }
    // 得到结果集中的字段值
    string value(int index)
    {
        int rowCount = mysql_num_fields(m_result);
        if(index >= rowCount|| index<0)
        {
            return string();
        }
        char * val = m_row[index];
        unsigned long length =  mysql_fetch_lengths(m_result)[index];
        return string(val,length);
    }
    // 事务操作
    bool transaction()
    {
        return mysql_autocommit(m_conn,false);
    }
    // 提交事务
    bool commit()
    {
        return mysql_commit(m_conn);
    }
    // 事务回滚
    bool roolback()
    {
        return mysql_rollback(m_conn);
    }
    // 刷新起始的空闲时间点
    void refreshAliveTime()
    {
        m_alivetime = steady_clock::now();
    }
    // 计算连接存活的总时长
    long long getAliveTime()
    {
        nanoseconds res = steady_clock::now() - m_alivetime;
        milliseconds millsec = duration_cast<milliseconds>(res);
        return millsec.count();
    }

private:
    void freeResult()
    {
        if(m_result)
        {
            mysql_free_result(m_result);
            m_result = nullptr;
        }
    }
    MYSQL *m_conn = nullptr;
    MYSQL_RES* m_result = nullptr;
    MYSQL_ROW m_row = nullptr;
    steady_clock::time_point m_alivetime;
};
