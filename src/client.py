import sys

import grpc

import hello_pb2
import hello_pb2_grpc


def say_hello(name: str, address: str = "localhost:50051") -> str:
    with grpc.insecure_channel(address) as channel:
        stub = hello_pb2_grpc.GreeterStub(channel)
        return stub.SayHello(hello_pb2.HelloRequest(name=name)).message


if __name__ == "__main__":
    print(say_hello(sys.argv[1] if len(sys.argv) > 1 else "world"))
