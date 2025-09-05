#include <iostream>
#include <string>
#include <hiredis/hiredis.h>
using namespace std;

int main(int argc, char *argv[])
{
    redisContext *context = redisConnect("127.0.0.1",6379);

    string key = "hello";
    string value = "world";
    redisReply *reply = (redisReply *)redisCommand(context,"SET %s %s",key.c_str(),value.c_str());
    freeReplyObject(reply);

    reply = (redisReply*)redisCommand(context,"GET %s",key.c_str());
    if (reply->type == REDIS_REPLY_STRING) {
        printf("GET command executed successfully. Value for key '%s': %s\n", key.c_str(), reply->str);
    } else {
        printf("Error: Unexpected reply type\n");
    }
    freeReplyObject(reply);

    redisFree(context);

    return 0;
}
