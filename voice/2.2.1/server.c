

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>

#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/epoll.h>
#include <string.h>

#define BUFFER_LENGTH 128
#define EVENTS_LENGTH 128

#define ITEM_LENGTH 1024

// listenfd, clientfd
struct sock_item
{ // conn_item

	int fd; // clientfd

	char *rbuffer;
	int rlength; //

	char *wbuffer;
	int wlength;

	int event;

	void (*recv_cb)(int fd, char *buffer, int length);
	void (*send_cb)(int fd, char *buffer, int length);

	void (*accept_cb)(int fd, char *buffer, int length);
};

struct eventblock
{
	struct sock_item *item;
	struct eventblock *next;
};

struct reactor
{
	int epfd;
	int blkcnt;
	struct eventblock *evblk;
};

int reactor_resize(struct reactor *r)
{
	if (r == NULL)
		return -1;
	// if (r->evblk == NULL)
	// {
	// 	struct sock_item *item = (struct sock_item *)calloc(EVENTS_LENGTH, sizeof(struct sock_item));
	// 	if (item == NULL)
	// 		return -4;
	// 	memset(item, 0, EVENTS_LENGTH * sizeof(struct sock_item));
	// 	struct eventblock *block = malloc(sizeof(struct eventblock));
	// 	if (block == NULL)
	// 	{
	// 		free(item);
	// 		return -5;
	// 	}
	// 	memset(block, 0, sizeof(struct eventblock));

	// 	block->item =item;
	// 	block->next =NULL;
	// 	r->evblk =block;
	// 	r->blkcnt++;
	// }
	struct eventblock *blk = r->evblk;

	while (blk!=NULL && blk->next != NULL)
	{
		blk = blk->next;
	}
	struct sock_item *item = (struct sock_item *)calloc(EVENTS_LENGTH, sizeof(struct sock_item));
	if (item == NULL)
		return -4;
	memset(item, 0, EVENTS_LENGTH * sizeof(struct sock_item));
	struct eventblock *block = malloc(sizeof(struct eventblock));
	if (block == NULL)
	{
		free(item);
		return -5;
	}
	memset(block, 0, sizeof(struct eventblock));

	block->item = item;
	block->next = NULL;

	if(blk == NULL)
	{
		r->evblk = block;
	}else{
		blk->next =block;
	}

	blk->next = block;
	r->blkcnt++;
	return 0;
}

struct sock_item *reactor_lookup(struct reactor *r, int sockfd)
{
	if (r == NULL)
		return NULL;
	if (r->evblk == NULL)
		return NULL;
	if (sockfd <= 0)
		return NULL;

	int blkidx = sockfd / ITEM_LENGTH;
	while (blkidx >= r->blkcnt)
	{
		reactor_resize(r);
	}

	int i = 0;
	struct eventblock *blk = r->evblk;
	while (i++ < blkidx)
	{
		blk = blk->next;
	}
	return &blk->item[sockfd % ITEM_LENGTH];
}

// thread --> fd
void *routine(void *arg)
{

	int clientfd = *(int *)arg;

	while (1)
	{

		unsigned char buffer[BUFFER_LENGTH] = {0};
		int ret = recv(clientfd, buffer, BUFFER_LENGTH, 0);
		if (ret == 0)
		{
			close(clientfd);
			break;
		}
		printf("buffer : %s, ret: %d\n", buffer, ret);

		ret = send(clientfd, buffer, ret, 0); //
	}
}

// socket -->
// bash --> execve("./server", "");
//
// 0, 1, 2
// stdin, stdout, stderr
int main()
{

	// block
	int listenfd = socket(AF_INET, SOCK_STREAM, 0); //
	if (listenfd == -1)
		return -1;
	// listenfd
	struct sockaddr_in servaddr;
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
	servaddr.sin_port = htons(9999);

	if (-1 == bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)))
	{
		return -2;
	}

#if 0 // nonblock
	int flag = fcntl(listenfd, F_GETFL, 0);
	flag |= O_NONBLOCK;
	fcntl(listenfd, F_SETFL, flag);
#endif

	listen(listenfd, 10);

	struct reactor *r = (struct reactor *)malloc(sizeof(struct reactor));
	if (r == NULL)
	{
		return -3;
	}
	// fd --> epoll
	r->epfd = epoll_create(1);

	struct epoll_event ev, events[EVENTS_LENGTH];
	ev.events = EPOLLIN;
	ev.data.fd = listenfd; //

	epoll_ctl(r->epfd, EPOLL_CTL_ADD, listenfd, &ev); //

	while (1)
	{ // 7 * 24

		int nready = epoll_wait(r->epfd, events, EVENTS_LENGTH, -1); // -1, ms
		printf("------- %d\n", nready);

		int i = 0;
		for (i = 0; i < nready; i++)
		{
			int clientfd = events[i].data.fd;

			if (listenfd == clientfd)
			{ // accept

				struct sockaddr_in client;
				socklen_t len = sizeof(client);
				int connfd = accept(listenfd, (struct sockaddr *)&client, &len);
				if (connfd == -1)
					break;

				printf("accept: %d\n", connfd);
				ev.events = EPOLLIN;
				ev.data.fd = connfd;
				epoll_ctl(r->epfd, EPOLL_CTL_ADD, connfd, &ev);

				// r->item[connfd].fd = connfd;
				// r->item[connfd].rbuffer = calloc(1,BUFFER_LENGTH);
				// r->item[connfd].rlength = 0;
				// r->item[connfd].wbuffer = calloc(1,BUFFER_LENGTH);
				// r->item[connfd].wlength = 0;

				// r->item[connfd].event =EPOLLIN;

				struct sock_item *item = reactor_lookup(r, connfd);
				item->fd = connfd;
				item->rbuffer = calloc(1, BUFFER_LENGTH);
				item->rlength = 0;

				item->wbuffer = calloc(1, BUFFER_LENGTH);
				item->wlength = 0;
			}
			else if (events[i].events & EPOLLIN)
			{ // clientfd

				// char rbuffer[BUFFER_LENGTH] = {0};
				struct sock_item *item = reactor_lookup(r, clientfd);

				char *rbuffer = item->rbuffer;
				char *wbuffer = item->wbuffer;
				int n = recv(clientfd, rbuffer, BUFFER_LENGTH, 0);
				if (n > 0)
				{
					rbuffer[n] = '\0';

					printf("recv: %s, n: %d\n", rbuffer, n);

					memcpy(wbuffer, rbuffer, BUFFER_LENGTH);

					ev.events = EPOLLOUT;
					ev.data.fd = clientfd;

					epoll_ctl(r->epfd, EPOLL_CTL_MOD, clientfd, &ev);
				}
				else if (n == 0)
				{
					free(rbuffer);
					free(wbuffer);
					struct sock_item *item = reactor_lookup(r, clientfd);
					item->fd = 0;
					close(clientfd);
				}
			}
			else if (events[i].events & EPOLLOUT)
			{
				struct sock_item *item = reactor_lookup(r, clientfd);
				char *wbuffer = item->wbuffer;
				int sent = send(clientfd, wbuffer, BUFFER_LENGTH, 0); //
				printf("sent: %d\n", sent);

				ev.events = EPOLLIN;
				ev.data.fd = clientfd;

				epoll_ctl(r->epfd, EPOLL_CTL_MOD, clientfd, &ev);
			}
		}
	}
}
