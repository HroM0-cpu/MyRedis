#pragma once
#include <unordered_map>
#include <optional>
#include <string>

class Storage {
	std::unordered_map<std::string, std::string> db;
public:
	void set(const std::string& key, const std::string& value);
	std::optional<std::string> get(const std::string& key);
	bool del(const std::string& key);
	bool exists(const std::string& key);
	size_t size() const;
};
