//
// Created by Bhattacharjee, Shubham on 13/11/25.
//

#include "KeyValueDB.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

namespace getsetdb {

    KeyValueDB::KeyValueDB(const string &fName) : fileName(fName) {}

    void KeyValueDB::set(const string &key, const string &value) {
        ofstream file(fileName, ios::app);
        if (!file) {
            cerr << "Error opening file for writing\n";
            return;
        }

        file << key << "=" << value << "\n";
        file.close();
    }

    std::string KeyValueDB::get(const string &key) {
        ifstream file(fileName);
        if (!file) {
            cerr << "Error opening file for reading\n";
            return "";
        }

        string line, value = "";

        while (getline(file, line)) {
            size_t pos = line.find('=');
            if (pos != string::npos) {
                string k = line.substr(0, pos);
                string v = line.substr(pos + 1);
                if (k == key)
                    value = v;  // last occurrence wins
            }
        }

        file.close();
        return value;
    }

} // namespace getsetdb
