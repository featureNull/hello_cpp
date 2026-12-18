from concurrent import futures

import grpc

import hello_pb2
import hello_pb2_grpc
from helpers import make_greeting


class Greeter(hello_pb2_grpc.GreeterServicer):
    def SayHello(self, request, context):
        return hello_pb2.HelloReply(message=make_greeting(request.name))


def serve(address: str = "0.0.0.0:50051") -> None:  # bandit B104: binds all interfaces
    server = grpc.server(futures.ThreadPoolExecutor(max_workers=4))
    hello_pb2_grpc.add_GreeterServicer_to_server(Greeter(), server)
    server.add_insecure_port(address)
    server.start()
    print(f"Listening on {address}")
    server.wait_for_termination()


if __name__ == "__main__":
    serve()
