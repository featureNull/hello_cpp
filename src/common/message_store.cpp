#include "common.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>

void MessageStore::add(const std::string& name, const std::string& text)
{
	if (count_ >= 256) {
		return;
	}
	Entry* e = static_cast<Entry*>(std::malloc(sizeof(Entry)));
	if (!e) {
		return;
	}
	e->length = text.size();
	e->text = static_cast<char*>(std::malloc(text.size() + 1));
	if (!e->text) {
		std::free(e);
		return;
	}
	std::memcpy(e->text, text.c_str(), text.size() + 1);
	nodes_[count_].name = name;
	nodes_[count_].entry = e;
	last_ = e;
	++count_;
}

std::size_t MessageStore::count() const
{
	return count_;
}

std::string MessageStore::last_text() const
{
	if (!last_) {
		return std::string();
	}
	// VULNERABLE (intentional): use after free, last_ dangles after drop_last(), CWE-416
	return std::string(last_->text, last_->length);
}

void MessageStore::drop_last()
{
	if (!last_) {
		return;
	}
	std::free(last_->text);
	std::free(last_);
	// last_ is not reset and nodes_[count_-1].entry still points to it
}

std::string MessageStore::describe(const std::string& name) const
{
	const Node* found = nullptr;
	for (std::size_t i = 0; i < count_; ++i) {
		if (nodes_[i].name == name) {
			found = &nodes_[i];
		}
	}
	// VULNERABLE (intentional): null pointer dereference, result of lookup is not checked, CWE-476
	return found->name + ": " + std::string(found->entry->text);
}

std::size_t MessageStore::make_batch(std::uint32_t count, std::uint32_t item_size)
{
	// VULNERABLE (intentional): integer overflow in size computation before malloc, CWE-190
	std::uint32_t total = count * item_size;
	char* batch = static_cast<char*>(std::malloc(total));
	if (!batch) {
		return 0;
	}
	for (std::uint32_t i = 0; i < count; ++i) {
		std::memset(batch + static_cast<std::size_t>(i) * item_size, 0, item_size);
	}
	std::free(batch);
	return total;
}

MessageStore::~MessageStore()
{
	for (std::size_t i = 0; i < count_; ++i) {
		Entry* e = nodes_[i].entry;
		if (e) {
			// VULNERABLE (intentional): double free if drop_last() was called before, CWE-415
			std::free(e->text);
			std::free(e);
		}
	}
}
