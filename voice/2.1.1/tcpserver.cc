#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/fcntl.h>
#include <pthread.h>
#include <sys/select.h>

#define BUF_SIZE 1024

void *routine(void *arg)
{
    int clientfd = *(int *)arg;
    while (1)
    {
        unsigned char buf[BUF_SIZE] = {0};
        int ret = recv(clientfd, buf, sizeof(buf), 0);
        if (ret == 0)
            break;
        printf("recv buffer : %s,ret : %d\n", buf, ret);
        ret = send(clientfd, buf, sizeof(buf), 0);
    }
    close(clientfd);
    return nullptr;
}

int main()
{
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1)
        return -1;

    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(9999);
    // 端口复用api，该函数必须在端口连接之前调用才有效
    int optval = 1;
    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
        return -2;
#if 0
    int flag = fcntl(listenfd,F_GETFL,0);
    flag |= O_NONBLOCK;
    fcntl(listenfd,F_SETFL,flag);
#endif

    listen(listenfd, 10);

#if 0
    struct sockaddr_in client;
    socklen_t len = sizeof(client);
    int clientfd = accept(listenfd, (struct sockaddr *)&client, &len);

    unsigned char buf[BUF_SIZE] = {0};
    int ret = recv(clientfd, buf, sizeof(buf), 0);
    if (ret == 0)
        close(clientfd);
    printf("recv buffer : %s,ret : %d\n", buf, ret);
    ret = send(clientfd, buf, sizeof(buf), 0);
    // printf("clientfd : %d\n",clientfd);
#elif 0
    while (1)
    {
        struct sockaddr_in client;
        socklen_t len = sizeof(client);
        int clientfd = accept(listenfd, (struct sockaddr *)&client, &len);
        pthread_t tid;

        pthread_create(&tid, nullptr, routine, &clientfd);
    }
#else
    fd_set rfds, wfds, rset, wset;

    FD_ZERO(&rfds);
    FD_SET(listenfd, &rfds);

    FD_ZERO(&wfds);

    int ret = 0;
    unsigned char buf[BUF_SIZE] = {0};
    int maxfd = listenfd;
    // int fd
    while (1)
    {
        rset = rfds;
        wset = wfds;

        int nready = select(maxfd + 1, &rset, &wset, nullptr, nullptr);
        if (FD_ISSET(listenfd, &rset))
        {
            printf("listenfd-----> \n");

            struct sockaddr_in client;
            socklen_t len = sizeof(client);
            int clientfd = accept(listenfd, (struct sockaddr *)&client, &len);

            FD_SET(clientfd, &rfds);
            if (clientfd > maxfd)
                maxfd = clientfd;
        }
        int i = 0;
        for (int i = listenfd + 1; i <= maxfd; i++)
        {
            if (FD_ISSET(i, &rset))
            {
                ret = recv(i, buf, sizeof(buf), 0);
                if (ret == 0)
                {
                    close(i);
                    FD_CLR(i, &rfds);
                }
                else if (ret > 0)
                {
                    printf("recv buffer : %s,ret : %d\n", buf, ret);
                    FD_SET(i, &wfds);
                }
            }
            else if (FD_ISSET(i, &wset))
            {
                ret = send(i, buf, sizeof(buf), 0);
                FD_CLR(i,&wfds);
                FD_SET(i, &rfds);
            }
        }
    }

#endif
    return 0;
}
