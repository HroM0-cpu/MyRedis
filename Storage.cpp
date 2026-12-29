#include "Storage.h"
#include <iostream>

void Storage::set(const std::string& key, const std::string& value) {
	db[key] = Entry(value, std::nullopt);
}

std::optional<std::string> Storage::get(const std::string& key){

	if (isExpired(key) || !db.contains(key)) {
		return std::nullopt;
	}
	return db[key].value;
}

bool Storage::del(const std::string& key) {
	if (isExpired(key)){
		return 0;
	}
	return db.erase(key);
}

bool Storage::exists(const std::string& key) {
	if (isExpired(key)) {
		return 0;
	}
	return db.contains(key);
}

size_t Storage::size(){
	auto now = std::chrono::steady_clock::now();
	std::erase_if(db, [now](const auto& item) {
		return item.second.expires_at.has_value() && now >= *item.second.expires_at;
		});
	return db.size();
}

bool Storage::expire(const std::string& key, int seconds) {
	if (isExpired(key) || !db.contains(key)) {
		return 0;
	}
	db[key].expires_at = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
	return true;
}

bool Storage::isExpired(const std::string& key) {
	if (db.contains(key)) {
		if (db[key].expires_at.has_value() && std::chrono::steady_clock::now() >= *db[key].expires_at)
		{
			db.erase(key);
			return 1;
		}
	}
	return 0;
}

long long Storage::ttl(const std::string& key) {
	if (isExpired(key) || !db.contains(key)) {
		return -2;
	}
	else if (!db[key].expires_at.has_value()) {
		return -1;
	}
	auto remaining = *db[key].expires_at - std::chrono::steady_clock::now();
	return std::chrono::duration_cast<std::chrono::seconds>(remaining).count();
}

bool Storage::save(const std::string& filename) {
	std::ofstream dump(filename);
	size();
	if(dump.is_open()){
		if (db.size() != 0) {
			for (auto& [key, value] : db) {
				if (db[key].expires_at.has_value())
				{
					dump << key << " " << db[key].value << " " << ttl(key) << "\n";
				}
				else
				{
					dump << key << " " << db[key].value << " " << -1 << "\n";
				}
			}
			dump.close();
			return true;
		}
		dump.close();
		return true;
	}
	else
	{
		return false;
	}
}

bool Storage::load(const std::string& filename) {
	std::ifstream dump(filename);
	std::string key;
	std::string value;
	long long ttl;
	if (dump.is_open()) {
		db.clear();
		while (dump >> key >> value >> ttl)
		{
			set(key, value);
			if (ttl > 0) {
				expire(key, static_cast<int>(ttl));
			}
		}
		return true;
	}
	return false;
}

