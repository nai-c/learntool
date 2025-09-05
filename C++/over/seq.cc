#include <iostream>
#include <vector>
#include <list>
using namespace std;

int main()
{
    vector<int> v1 = {1,2,3,4,5};
    vector<int> v2 = {-3,-2,-1,0,1,2,3,4,5};
    //将v1赋值给v1
    // v2.assign(v1.begin(),v1.end());
    // for (auto &&i : v2)
    // {
    //     cout<<i<<" ";
    // }
    swap(v1,v2);
    
    for (auto &&i : v1)
    {
        cout<<i<<" ";
    }
    cout<<endl;
    v2.insert(v2.begin(),0);
    for (auto &&i : v2)
    {
        cout<<i<<" ";
    }
    cout<<endl;
    v2.insert(v2.begin(),v1.begin(),v1.begin()+3);
    for (auto &&i : v2)
    {
        cout<<i<<" ";
    }
    cout<<endl;
    string s="5";
    int x = stoi(s,0,10);
    cout<<x<<endl;
    return 0;
}