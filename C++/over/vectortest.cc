#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int arr[5] = {1, 2, 3, 4, 5};
    vector<int> v(10, 5);
    vector<int> v1(begin(arr), end(arr));
    for (auto &x : v1)
        cout << x << endl;
    cout << "--------------------" << endl;
    vector<int>::iterator it = v1.begin();
    while (it != v1.end())
    {
        cout << *it << endl;
        ++it;
    }

    return 0;
}