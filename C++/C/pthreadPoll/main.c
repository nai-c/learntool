#include "threadpool.h"
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void taskFunc(void *arg)
{
    int num = *(int*)arg;
    printf("thread %ld is working,number = %d ,tid = %d\n",pthread_self(),num);
    sleep(1);
}

int main()
{
    ThreadPool* pool =  threadPoolCreate(3,10,100);
    for (int i = 0; i < 100; i++)
    {
        int *num = (int*)malloc(sizeof(int));
        *num = i+10;
        threadPoolAdd(pool,taskFunc,num);
    }
    sleep(30);

    threadPoolDestroy(pool);
    
    return 0;
}