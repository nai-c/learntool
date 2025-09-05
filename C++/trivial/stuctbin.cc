#include <iostream>
#include <map>
#include <iomanip>
using namespace std;

int main()
{
    map<string,int> city;
    city["beijing"]=1;
    city["shanghai"]=2;
    city["shenzhen"]=3;
    city["zhengzhou"]=4;

    for (auto &[cityname,citynum] : city)
    {
        cout<<setw(10)<<cityname<<" : "<<citynum<<endl;
    }
    
    return 0;
}