#include <iostream>
#include <utility>
using namespace std;

int func(int a)
{
    return a;
}

int main()
{
    string s1;
    string s2(s1);
    s2 = s1;
    string s3("value");
    s3="value";
    string s4(10,'c');
    string s;
    getline(cin,s,'\n');
    auto size = s.size();
    cout<<s<<" "<<size<<endl;    
    return 0;
}