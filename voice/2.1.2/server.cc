#include <iostream>
#include <cstring>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/fcntl.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/epoll.h>
using namespace std;
#define BUF_SIZE 1024
#define EPOLL_SIZE 1024

char wbuf[BUF_SIZE] = {0};
char rbuf[BUF_SIZE] = {0};

struct sock_item
{
    int fd; // clientfd

    char *rbuf;
    int rlen;

    char *wbuf;
    int wlen;

    int event;

    void (*recv_cb)(int fd,char *buf,int len);
    void (*send_cb)(int fd,char *buf,int len);
    void (*accept_cb)(int fd,char *buf,int len);
};

struct reactor
{
    int epfd;
};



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
#elif 0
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
                FD_CLR(i, &wfds);
                FD_SET(i, &rfds);
            }
        }
    }
#elif 1
    int epfd = epoll_create(1);

    struct epoll_event ev, events[EPOLL_SIZE];
    ev.events = EPOLLIN;
    ev.data.fd = listenfd;

    epoll_ctl(epfd, EPOLL_CTL_ADD, listenfd, &ev);

    while (1)
    {
        int nready = epoll_wait(epfd, events, EPOLL_SIZE, 1000);
        cout << "----> " << nready << endl;
        int i = 0;
        for (i = 0; i < nready; i++)
        {
            int clientfd = events[i].data.fd;

            if (listenfd == clientfd)
            {
                struct sockaddr_in clinet;
                socklen_t len = sizeof(clinet);
                int connfd = accept(listenfd, (struct sockaddr *)&clinet, &len);

                cout << "accept : " << connfd << endl;
                ev.events = EPOLLIN | EPOLLET;
                ev.data.fd = connfd;
                epoll_ctl(epfd, EPOLL_CTL_ADD, connfd, &ev);
            }
            else if (events[i].events & EPOLLIN)
            {

                int ret = 0;

                ret = recv(clientfd, rbuf, BUF_SIZE, 0);
                if (ret > 0)
                {
                    rbuf[ret] = '\0';
                    cout << rbuf;
                    memcpy(wbuf, rbuf, BUF_SIZE);
                    ev.events = EPOLLOUT;
                    ev.data.fd = clientfd;

                    epoll_ctl(epfd, EPOLL_CTL_MOD, clientfd, &ev);
                }
            }
            else if (events[i].events & EPOLLOUT)
            {
                send(clientfd, wbuf, sizeof(wbuf), 0);
                ev.events = EPOLLIN;
                ev.data.fd = clientfd;
                epoll_ctl(epfd, EPOLL_CTL_MOD, clientfd, &ev);
            }
        }
    }

#endif
    return 0;
}
