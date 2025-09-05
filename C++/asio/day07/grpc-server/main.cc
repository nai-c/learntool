#include <iostream>
#include <memory>
#include <grpcpp/grpcpp.h>
#include "demo.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using hello::Greeter;
using hello::HelloReply;
using hello::HelloRequest;

class GreeterServicelmpl final : public Greeter::Service
{
    ::grpc::Status SayHello(::grpc::ServerContext *context, const ::hello::HelloRequest *request,
                            ::hello::HelloReply *response) override
    {
        std::string prefix("llfc grpc server has received: ");
        response->set_message(prefix + request->message());
        return Status::OK;
    }
};

void RunServer()
{
    std::string server_address("0.0.0.0:8080");
    GreeterServicelmpl service;
    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "server listening on " << server_address << std::endl;
    server->Wait();
}

int main(int argc, char *argv[])
{
    RunServer();
    return 0;
}
