#include <iostream>
#include <grpcpp/grpcpp.h>
#include "echo.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;
using echo::EchoRequest;
using echo::EchoResponse;
using echo::EchoService;

class EchoClient {
public:
    // Channel = connection to server
    EchoClient(std::shared_ptr<Channel> channel)
        : stub_(EchoService::NewStub(channel)) {}

    std::string Echo(const std::string& msg) {
        // Request banao
        EchoRequest request;
        request.set_message(msg);

        // Response container
        EchoResponse response;

        // Context — timeout, metadata etc
        ClientContext context;

        // RPC call karo — blocking
        Status status = stub_->Echo(&context,
                                    request,
                                    &response);

        if(status.ok()) {
            return response.message();
        }
        return "Error: " + status.error_message();
    }

private:
    std::unique_ptr<EchoService::Stub> stub_;
};

int main() {
    // Server se connect karo
    auto channel = grpc::CreateChannel(
        "localhost:50051",
        grpc::InsecureChannelCredentials());

    EchoClient client(channel);

    std::string msg = "Hello gRPC!";
    std::string reply = client.Echo(msg);

    std::cout << "Bheja:  " << msg << std::endl;
    std::cout << "Mila:   " << reply << std::endl;

    return 0;
}
