# gRPC Echo Server — C++

Simple gRPC Echo service in C++ using Protocol Buffers.

## Architecture
Client → Protobuf serialize → HTTP/2 → Server
Server → Echo() implement → response wapas
## Files
- `echo.proto`   — Service definition
- `server.cc`    — gRPC server implementation
- `client.cc`    — gRPC client

## Concepts
- Protocol Buffers (field numbers, binary encoding)
- gRPC service definition
- Stub (client side)
- Service implementation (server side)
- HTTP/2 transport

## Build
```bash
mkdir build && cd build
cmake ..
make -j4
```

## Run
```bash
# Terminal 1
./server

# Terminal 2
./client
```

## Flow

client.cc:
stub_->Echo(request)
↓ Protobuf + HTTP/2
server.cc:
Echo() called → "Echo: " + message
↓ response
client:
response.message() = "Echo: Hello gRPC!"
