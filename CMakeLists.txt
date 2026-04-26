cmake_minimum_required(VERSION 3.16)
project(echo_grpc)

set(CMAKE_CXX_STANDARD 17)

# gRPC aur Protobuf dhundho
find_package(gRPC CONFIG REQUIRED)
find_package(Protobuf CONFIG REQUIRED)

# Server executable
add_executable(server
    server.cc
    echo.pb.cc
    echo.grpc.pb.cc
)
target_link_libraries(server
    gRPC::grpc++
    protobuf::libprotobuf
)

# Client executable
add_executable(client
    client.cc
    echo.pb.cc
    echo.grpc.pb.cc
)
target_link_libraries(client
    gRPC::grpc++
    protobuf::libprotobuf
)
