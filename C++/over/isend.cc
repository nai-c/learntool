#include <iostream>


int main(int argc, char const *argv[])
{
    int a = 0x1234;
    char c = (char)a;
    if(c == 0x12){
        std::cout << "大端\n";
    }else{
        std::cout << "小端\n";
    }
    return 0;
}
