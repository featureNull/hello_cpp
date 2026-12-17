#pragma once

#include <grpcpp/grpcpp.h>

#include <mutex>

#include "common.h"
#include "message.grpc.pb.h"

class MessageServiceImpl final : public demo::MessageService::Service {
public:
	grpc::Status Send(grpc::ServerContext* context, const demo::MessageRequest* request,
		demo::MessageReply* reply) override;
	grpc::Status Upload(grpc::ServerContext* context, grpc::ServerReader<demo::Chunk>* reader,
		demo::UploadReply* reply) override;

private:
	std::string handle_command(const std::string& text);

	std::mutex mutex_;
	MessageStore store_;
};
