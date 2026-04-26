#include <iostream>
#include <grpcpp/grpcpp.h>
#include "echo.grpc.pb.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using echo::EchoRequest;
using echo::EchoResponse;
using echo::EchoService;

// Service implement karo
class EchoServiceImpl final : public EchoService::Service {
public:
    // Proto mein likha tha rpc Echo()
    // Yahan implement karo
    Status Echo(ServerContext* context,
                const EchoRequest* request,
                EchoResponse* response) override {

        std::string msg = request->message();
        std::cout << "Mila: " << msg << std::endl;

        // response set karo
        response->set_message("Echo: " + msg);

        return Status::OK;
    }
};

int main() {
    std::string address = "0.0.0.0:50051";

    EchoServiceImpl service;

    // Server banao
    ServerBuilder builder;
    builder.AddListeningPort(address,
        grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<Server> server = builder.BuildAndStart();
    std::cout << "Server ready: " << address << std::endl;

    server->Wait();
    return 0;
}
