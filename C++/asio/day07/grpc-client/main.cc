#include <iostream>
#include <memory>
#include <grpcpp/grpcpp.h>
#include "demo.grpc.pb.h"
#include <string>

using grpc::ClientContext;
using grpc::Channel;
using grpc::Status;
using hello::HelloReply;
using hello::HelloRequest;
using hello::Greeter;


class FCClient
{
public:
    FCClient(std::shared_ptr<Channel> channel):stub_(Greeter::NewStub(channel))
    {
    }

    std::string SayHello(std::string name){
        ClientContext context;
        HelloReply reply;
        HelloRequest request;
        request.set_message(name);

        Status status = stub_->SayHello(&context,request,&reply);

        if(status.ok()){
            return reply.message();
        }else{
            return "falure"+status.error_message();
        }
    }
private:
    std::unique_ptr<Greeter::Stub> stub_;
};


int main(int argc, char *argv[])
{
    auto channel = grpc::CreateChannel("127.0.0.1:8080",grpc::InsecureChannelCredentials());
    FCClient clinet(channel);
    std::string result = clinet.SayHello("hello ,www.baidu.com");
    std::cout<<"get result :"<<result<<std::endl;
    return 0;
}


