#include "Storage.h"
#include <iostream>

void Storage::set(const std::string& key, const std::string& value) {
	db[key] = value;
}

std::optional<std::string> Storage::get(const std::string& key){

	if (db.contains(key)) {
		return db[key];
	}
	return std::nullopt;
}

bool Storage::del(const std::string& key) {
	return db.erase(key);
}

bool Storage::exists(const std::string& key) {
	return db.contains(key);
}

size_t Storage::size() const {
	return db.size();
}

