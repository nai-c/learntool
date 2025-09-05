#include <iostream>
#include <unistd.h>
#include <string>
#include <mysql/mysql.h>

using namespace std;

const string host = "127.0.0.1";
const string user = "connector";
const string passwd = "123456";
const string db = "conn";
const unsigned int port = 3306;

int main()
{
    cout << "mysql client version: " << mysql_get_client_info() << endl;
    MYSQL *mfp = mysql_init(nullptr);
    if (nullptr == mfp)
    {
        cerr << "init mysql error" << endl;
        return 1;
    }

    if (mysql_real_connect(mfp, host.c_str(), user.c_str(), passwd.c_str(), db.c_str(), port, nullptr, 0) == nullptr)
    {
        cerr << "connect mysql error" << endl;
        return 2;
    }
    // cout << "connect mysql success" << endl;

    mysql_set_character_set(mfp, "utf8");
    // string sql = "update user set name='Jimmy' where id=1";
    // string sql = "insert into user (name,age,telphone) values('peter',19,'654782213')";
    // string sql = "insert into user (name,age,telphone) values('张三',19,'65478245')";
    // string sql = "delete from user where id=1";
    string sql = "select * from user";
    int n = mysql_query(mfp, sql.c_str());

    if (n == 0)
    {
        
        cout << sql << " success: " << n << endl;
    }
    else
    {
        cerr << sql << "error: " << n << endl;
        return 3;
    }
    MYSQL_RES *res = mysql_store_result(mfp);
    if (nullptr == res)
    {
        cerr << "mysql_store_result error" << endl;
        return 4;
    }
    int rows = mysql_num_rows(res);
    int fields = mysql_num_fields(res);
    cout<<"行: "<<rows<<endl;
    cout<<"列: "<<fields<<endl;

    MYSQL_FIELD *fields_array = mysql_fetch_fields(res);
    for (int i = 0; i < fields; i++)
    {
        cout<<fields_array[i].name<<"\t";
    }
    cout<<"\n";

    for (int i = 0; i < rows; i++)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        for (int j = 0; j < fields; j++)
        {
            cout<<row[j]<<"\t";
        }
        cout<<endl;
    }
    
    cout<<fields_array[0].db<<" "<<fields_array[0].table<<endl;
    // std::string sql;
    // while (true)
    // {
    //     cout << "mysql>";
    //     if (!getline(cin, sql) || sql == "quit")
    //     {
    //         cout << "bye!" << endl;
    //         break;
    //     }
    //     int n = mysql_query(mfp, sql.c_str());
    //     if (n == 0)
    //     {
    //         cout << sql << "success: " << n << endl;
    //     }
    //     else
    //     {
    //         cerr << sql << "error: " << n << endl;
    //     }
    // }
    mysql_free_result(res);
    mysql_close(mfp);
    return 0;
}