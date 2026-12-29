#pragma once
#include <unordered_map>
#include <optional>
#include <string>
#include <chrono>
#include <fstream>

class Storage {
	struct Entry {
		std::string value;
		std::optional<std::chrono::steady_clock::time_point> expires_at;
	};
	std::unordered_map<std::string, Entry> db;

	bool isExpired(const std::string& key);

public:
	explicit Storage(const std::string& filename = "dump.db") { load(filename); }

	void set(const std::string& key, const std::string& value);
	std::optional<std::string> get(const std::string& key);
	bool del(const std::string& key);
	bool exists(const std::string& key);
	size_t size();
	bool expire(const std::string& key, int seconds);
	long long ttl(const std::string& key);
	bool save(const std::string& filename = "dump.db");
	bool load(const std::string& filename = "dump.db");
};
