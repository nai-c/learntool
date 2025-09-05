#include <fcntl.h>

void set(int fd)
{
    int flag = fcntl(fd,F_GETFL,0);
    fcntl(fd,F_SETFL,flag|O_NONBLOCK);
}


int main()
{
    return ;
}