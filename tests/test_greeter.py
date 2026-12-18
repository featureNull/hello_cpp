from concurrent import futures

import grpc

import hello_pb2
import hello_pb2_grpc
from server import Greeter


def test_say_hello():
    server = grpc.server(futures.ThreadPoolExecutor(max_workers=1))
    hello_pb2_grpc.add_GreeterServicer_to_server(Greeter(), server)
    port = server.add_insecure_port("127.0.0.1:0")
    server.start()
    try:
        with grpc.insecure_channel(f"127.0.0.1:{port}") as channel:
            stub = hello_pb2_grpc.GreeterStub(channel)
            reply = stub.SayHello(hello_pb2.HelloRequest(name="GitHub"))
        assert reply.message == "Hello, GitHub!"
    finally:
        server.stop(0)
