#include <sys/socket.h>
#include <sys/select.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <netinet/in.h>
#include <cstring>

using namespace std;

int main(int argc, char *argv[])
{
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1)
        return -1;

    sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(8888);

    if (bind(listenfd, (sockaddr *)&saddr, sizeof(saddr)) == -1)
        return -2;
    if (listen(listenfd, 10) == -1)
        return -3;

    vector<int> clientfds;
    int maxfd;

    while (true)
    {
        fd_set readset;
        FD_ZERO(&readset);

        FD_SET(listenfd, &readset);

        maxfd = listenfd;
        int len = clientfds.size();
        for (int i = 0; i < len; i++)
        {
            if (clientfds[i] != -1)
            {
                FD_SET(clientfds[i], &readset);

                if (maxfd < clientfds[i])
                    maxfd = clientfds[i];
            }
        }
        timeval tm;
        tm.tv_sec = 1;
        tm.tv_usec = 0;
        int ret = select(maxfd + 1, &readset, nullptr, nullptr, nullptr);

        if (ret == -1)
        {
            if (errno != EINTR)
                break;
        }
        else if (ret == 0)
        {
            continue;
        }
        else
        {
            if (FD_ISSET(listenfd, &readset))
            {
                sockaddr_in client;
                socklen_t clen = sizeof(client);

                int clientfd = accept(listenfd, (sockaddr *)&client, &clen);
                if (clientfd == -1)
                    break;
                cout << "accept a client connection, fd: " << clientfd << endl;
                clientfds.push_back(clientfd);
            }
            else
            {
                char rbuf[64];
                int len = clientfds.size();
                for (int i = 0; i < len; ++i)
                {
                    if (clientfds[i] != -1 && FD_ISSET(clientfds[i], &readset))
                    {
                        memset(rbuf, 0, sizeof(rbuf));

                        int length = recv(clientfds[i], rbuf, 64, 0);
                        if (length <= 0)
                        {
                            cout << "recv data error, clientfd: " << clientfds[i] << endl;
                            close(clientfds[i]);

                            clientfds[i] = -1;
                            continue;
                        }
                        cout << "clientfd: " << clientfds[i] << ", recv data: " << rbuf << endl;
                    }
                }
            }
        }
    }

    int len = clientfds.size();
    for (auto e : clientfds)
    {
        if (e != -1)
            close(e);
    }
    close(listenfd);
    return 0;
}