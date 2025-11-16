#include <iostream>
#include <string>
#include <sstream>
#include "KeyValueDB.h"

using namespace std;
using namespace getsetdb;

int main() {
    KeyValueDB db("data.db");

    cout << "Simple Key-Value DB CLI\n";
    cout << "Commands:\n";
    cout << "  set <key> <value>\n";
    cout << "  get <key>\n";
    cout << "  exit\n\n";

    while (true) {
        cout << "> ";

        string line;
        getline(cin, line);

        if (line.empty()) continue;

        stringstream ss(line);
        string command;
        ss >> command;

        // ---------------- EXIT ----------------
        if (command == "exit") {
            cout << "Goodbye!\n";
            break;
        }

        // ---------------- SET ----------------
        if (command == "set") {
            string key, value;
            ss >> key >> value;

            if (key.empty() || value.empty()) {
                cout << "Usage: set <key> <value>\n";
                continue;
            }

            db.set(key, value);
            cout << "OK\n";
            continue;
        }

        // ---------------- GET ----------------
        if (command == "get") {
            string key;
            ss >> key;

            if (key.empty()) {
                cout << "Usage: get <key>\n";
                continue;
            }

            string value = db.get(key);
            if (value.empty()) {
                cout << "(not found)\n";
            } else {
                cout << value << "\n";
            }
            continue;
        }

        // ---------------- UNKNOWN COMMAND ----------------
        cout << "Unknown command: " << command << "\n";
        cout << "Commands: set, get, exit\n";
    }

    return 0;
}
