#include <iostream>
#include <string>
#include <unordered_map>
#include <sstream>
#include <vector>

using namespace std;

int main() {
	unordered_map<string, string> db;
	string line;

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
			db[tokens[1]] = tokens[2];
			cout << "OK" << endl;
		}
		else if(cmd == "GET" && tokens.size() == 2) {
			if (db.contains(tokens[1]))
			{
				cout << db[tokens[1]] << endl;
			}
			else
			{
				cout << "Key not found" << endl;
			}
		}
		else if (cmd == "DEL" && tokens.size() == 2) {
			if (db.erase(tokens[1]) == 0) {
				cout << "Key not found" << endl;
			}
		}
		else if (cmd == "EXISTS" && tokens.size() == 2) {
			if (db.contains(tokens[1])){
				cout << 1 << endl;
			}
			else {
				cout << 0 << endl;
			}
		}
		else if (cmd == "SIZE" && tokens.size() == 1){
			cout << db.size() << endl;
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
				<< "EXIT - exit the program" << endl;
		}
		else if(cmd != "") {
			cout << "Wrong command, enter HELP to view commands" << endl;
		}

	}

}