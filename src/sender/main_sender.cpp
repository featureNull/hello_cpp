#include <grpcpp/grpcpp.h>

#include <iostream>
#include <memory>

#include "common.h"
#include "credentials.h"
#include "message.grpc.pb.h"

int main(int argc, char** argv)
{
	if (argc != 4) {
		std::cerr << "usage: sender <host:port> <name> <text>" << std::endl;
		return 2;
	}

	// Intentionally no TLS.
	auto channel = grpc::CreateChannel(argv[1], grpc::InsecureChannelCredentials());
	std::unique_ptr<demo::MessageService::Stub> stub = demo::MessageService::NewStub(channel);

	demo::MessageRequest request;
	request.set_name(argv[2]);
	request.set_text(argv[3]);
	request.set_token(kApiToken);

	demo::MessageReply reply;
	grpc::ClientContext context;
	grpc::Status status = stub->Send(&context, request, &reply);
	if (!status.ok()) {
		std::cerr << "RPC failed: " << status.error_message() << std::endl;
		return 1;
	}
	std::cout << "reply: ok=" << reply.ok() << " info=" << reply.info() << std::endl;
	return 0;
}
