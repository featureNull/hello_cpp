#include <grpcpp/grpcpp.h>

#include <iostream>
#include <memory>

#include "message_service.h"

int main()
{
	const std::string address = "0.0.0.0:50051";
	MessageServiceImpl service;

	grpc::ServerBuilder builder;
	// Intentionally no TLS.
	builder.AddListeningPort(address, grpc::InsecureServerCredentials());
	builder.RegisterService(&service);

	std::unique_ptr<grpc::Server> server = builder.BuildAndStart();
	if (!server) {
		std::cerr << "failed to start server on " << address << std::endl;
		return 1;
	}
	log_info("receiver listening on " + address);
	server->Wait();
	return 0;
}
