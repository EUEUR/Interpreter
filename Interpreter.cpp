#include <iostream>
#include<string>
#include<vector>
#include <unordered_map>
#include<string.h>
using namespace std;

enum class TYPE{INT,STRING};
unordered_map<string, int> memory;
struct variable {
	string name;
	int value;

};

bool isDigit(string s) {
	for (int i = 0; i < s.size(); i++) {
		if (not (s[i] >= '0' and s[i] <= '9'))return false;
	}
	return true;
}

int getFromString(string variableName) {
	if (isDigit(variableName)) {
		return stoi(variableName);
	}
	else {
		if (memory.find(variableName)!= memory.end())
			return memory[variableName];
		else {
			cout << variableName << " not in mem or a number";
			return false;
		}
	}
}


int main() {
	string s;
	string temp = "";
	
	while (getline(cin, s)) {
		vector<string> sepparated;
		for (int i = 0; i < s.length(); i++) {
			if (s[i] == ' ') {
				if (!temp.empty()) {
					sepparated.push_back(temp);
					temp = "";
				}
			}
			else {
				temp = temp + s[i];
			}
		}
		if (!temp.empty()) {
			sepparated.push_back(temp);
			temp = "";
		}
		for (int i = 0; i < sepparated.size(); i++) {
			if (sepparated[i] == "*") {
				if (i > 0 && i + 1 < sepparated.size()) {
					int left = getFromString(sepparated[i - 1]);
					int right = getFromString(sepparated[i + 1]);
					int result = left * right;
					sepparated[i - 1] = to_string(result);
					sepparated.erase(sepparated.begin() + i);
					sepparated.erase(sepparated.begin() + i);
					i--;
				}
				else {
					cout << "missing assignment" << endl;
				}
			}
		
		}

		for (int i = 0; i < sepparated.size(); i++) {
			if (sepparated[i] == "+") {
				if (i > 0 && i + 1 < sepparated.size()) {
					int left = getFromString(sepparated[i - 1]);
					int right = getFromString(sepparated[i + 1]);
					int result = left + right;
					sepparated[i - 1] = to_string(result);
					sepparated.erase(sepparated.begin() + i);
					sepparated.erase(sepparated.begin() + i);
					i--;
				}
				else {
					cout << "missing assignment"<<endl;
				}
			}
		}
		for (int i = 0; i < sepparated.size(); i++) {
			if (sepparated[i] == "=") {
				if (i > 0 and i+1<sepparated.size()) {
					string varName = sepparated[i - 1];
					string varValue = sepparated[i + 1];

					memory[varName] = getFromString(varValue);
				}
				else {
					cout <<"missing assignment" << endl;
				}
			}
		}
		for (int i = 0; i < sepparated.size(); i++) {
			if (sepparated[i] == "print" and i + 1 < sepparated.size()) {
				string varName = sepparated[i + 1];
				if (memory.find(varName) != memory.end()) {
					cout << memory[varName] << endl;
				}
				else {
					cout << "Error: Variable " << varName << " not defined." << endl;
				}
			}
		}

		for (int i = 0; i < sepparated.size(); i++) {
			if (sepparated[i] == "delete" and i + 1 < sepparated.size()) {
				string varName = sepparated[i + 1];
				if (memory.find(varName) != memory.end()) {
					memory.erase(varName);
					cout << "deleted " << varName;
				}
				else {
					cout << "Error: Variable " << varName << " not defined." << endl;
				}
				sepparated.clear();
				break;
			}
		}

		if (sepparated[0] == "clear_mem") {
			memory.clear();
			cout << "Memory cleared." << endl;
		}
		if (sepparated[0] == "show_mem") {
			cout << "------------------------" << endl;
			cout << " VARIABLE | VALUE       " << endl;
			cout << "------------------------" << endl;
			for (const auto& pair : memory) {
				cout << pair.first << " = " << pair.second << endl;
			}
		}

		cout << "\n";
	}
	return 0;
}