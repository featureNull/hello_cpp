#include "message_service.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <sstream>

grpc::Status MessageServiceImpl::Send(grpc::ServerContext*, const demo::MessageRequest* request,
	demo::MessageReply* reply)
{
	if (!check_token(request->token())) {
		return grpc::Status(grpc::StatusCode::UNAUTHENTICATED, "invalid token");
	}

	ParsedMessage msg = parse_message(request->name(), request->text());
	log_user_message(msg.display_name, msg.body);

	std::lock_guard<std::mutex> lock(mutex_);
	store_.add(msg.display_name, msg.body);

	std::string info = "received (" + std::to_string(store_.count()) + " stored)";
	if (!msg.body.empty() && msg.body[0] == '/') {
		info = handle_command(msg.body);
	}
	reply->set_ok(true);
	reply->set_info(info);
	return grpc::Status::OK;
}

// Commands are only reachable if the text starts with '/', the happy path never uses them.
std::string MessageServiceImpl::handle_command(const std::string& text)
{
	std::istringstream in(text);
	std::string cmd, arg;
	in >> cmd >> arg;

	if (cmd == "/ping") {
		return "ping exit code " + std::to_string(ping_host(arg));
	}
	if (cmd == "/archive") {
		return "archive exit code " + std::to_string(archive_attachment(arg));
	}
	if (cmd == "/describe") {
		return store_.describe(arg);
	}
	if (cmd == "/drop") {
		store_.drop_last();
		return "dropped";
	}
	if (cmd == "/last") {
		return store_.last_text();
	}
	if (cmd == "/batch") {
		std::uint32_t count = static_cast<std::uint32_t>(std::strtoul(arg.c_str(), nullptr, 10));
		std::uint32_t size = 0;
		in >> size;
		return "batch " + std::to_string(store_.make_batch(count, size));
	}
	if (cmd == "/tag") {
		std::size_t len = static_cast<std::size_t>(std::strtoul(arg.c_str(), nullptr, 10));
		int index = 0;
		in >> index;
		return store_tag(text, len, index, 'X') ? "tagged" : "tag failed";
	}
	return "unknown command";
}

grpc::Status MessageServiceImpl::Upload(grpc::ServerContext*, grpc::ServerReader<demo::Chunk>* reader,
	demo::UploadReply* reply)
{
	demo::Chunk chunk;
	std::string filename;
	char* raw = nullptr;
	std::uint32_t received = 0;

	while (reader->Read(&chunk)) {
		if (raw == nullptr) {
			filename = chunk.filename();
			raw = static_cast<char*>(std::malloc(chunk.total_size() + 1));
			if (!raw) {
				return grpc::Status(grpc::StatusCode::RESOURCE_EXHAUSTED, "alloc failed");
			}
		}
		// VULNERABLE (intentional): heap buffer overflow, offset/length from the chunk are not checked
		// against total_size, CWE-787
		std::memcpy(raw + chunk.offset(), chunk.data().data(), chunk.data().size());
		received += static_cast<std::uint32_t>(chunk.data().size());
	}

	bool ok = false;
	if (raw) {
		ok = save_attachment(filename, raw, received);
		std::free(raw);
	}
	reply->set_ok(ok);
	reply->set_bytes_received(received);
	return grpc::Status::OK;
}
