#include <iostream>
#include <string>
#include <unordered_map>
#include <sstream>
#include <vector>
#include "Storage.h"

using namespace std;

int main() {
	string line;
	Storage storage;

	cout << "Enter command: " << endl;
	while(true)
	{
		cout << "> ";

		getline(cin, line);
		istringstream iss(line);
		vector<string> tokens;
		string word;
		while (iss >> word)
		{
			tokens.push_back(word);
		}

		if (tokens.empty()) {
			continue;
		}

		const string cmd = tokens[0];

		if (cmd == "SET" && tokens.size() == 3) {
			storage.set(tokens[1], tokens[2]);
			cout << "OK" << endl;
		}
		else if (cmd == "GET" && tokens.size() == 2) {
			auto val = storage.get(tokens[1]);
			if (val.has_value()) {
				cout << *val << endl;
			}
			else {
				cout << "Key not found" << endl;
			}
		}
		else if (cmd == "DEL" && tokens.size() == 2) {
			cout << storage.del(tokens[1]) << endl;
		}
		else if (cmd == "EXISTS" && tokens.size() == 2) {
			cout << storage.exists(tokens[1]) << endl;
		}
		else if (cmd == "SIZE" && tokens.size() == 1){
			cout << storage.size() << endl;
		}
		else if (cmd == "EXPIRE" && tokens.size() == 3) {
			try {
				int seconds = std::stoi(tokens[2]);
				if (seconds <= 0) {
					cout << "ERR invalid expire time" << endl;
				}
				else {
					cout << (storage.expire(tokens[1], seconds) ? 1 : 0) << endl;
				}
			}
			catch (std::exception&) {
				cout << "ERR value is not an integer or out of range" << endl;
			}
		}
		else if (cmd == "TTL" && tokens.size() == 2) {
			cout << storage.ttl(tokens[1]) << endl;
		}
		else if (cmd == "SAVE" && tokens.size() == 1) {

			if (storage.save()) {
				cout << 1 << endl;
			}
			else {
				cout << 0 << endl;
			}
		}
		else if (cmd == "LOAD" && tokens.size() == 1) {
			if (storage.load()) {
				cout << 1 << endl;
			}
			else
			{
				cout << 0 << endl;
			}
		}
		else if (cmd == "EXIT" && tokens.size() == 1) {
			break;
		}
		else if (cmd == "HELP" && tokens.size() == 1) {
			cout << "Command list:" << endl
				<< "SET <key> <value> - writes data by key" << endl
				<< "GET <key> - returns the value by key" << endl
				<< "DEL <key> - delete value by key" << endl
				<< "EXISTS <key> - checks for the existence of a key (1 - exists, 0 - does not exist)" << endl
				<< "SIZE - returns the current number of keys" << endl
				<< "EXPIRE <key> <seconds> - writes data to the key and sets it to TTL" << endl
				<< "TTL <key> - returns TTL by key" << endl
				<< "SAVE - save data in file dump.db" << endl
				<< "LOAD - load data from file dump.db" << endl
				<< "EXIT - exit the program" << endl;
		}
		else if(cmd != "") {
			cout << "Wrong command, enter HELP to view commands" << endl;
		}

	}

}