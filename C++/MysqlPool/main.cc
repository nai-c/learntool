#include <iostream>
#include <memory>
#include "ConnectionPool.hpp"
using namespace std;

int query()
{
    MysqlConn conn;
    conn.connect("root","123456","test","127.0.0.1");
    string sql = "insert into userinfo values(3,'lisi','研发部门','2020-12-08')";
    bool flag = conn.update(sql);
    cout<< "flag value: "<<flag<<endl;

    sql = "select * from userinfo";
    conn.query(sql);
    while (conn.next())
    {
        cout<<conn.value(0)<<", "<<conn.value(1)<<", "<<conn.value(2)<<", "<<conn.value(3)<<endl;
    }
    return 0;
}

int main()
{
    query();
    return 0;
}