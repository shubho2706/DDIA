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

        long offset = file.tellp();
        file << key << "=" << value << "\n";
        index[key] = offset;

        file.close();
    }

    std::string KeyValueDB::get(const string &key) {
        std::ifstream file(fileName);
        if (!file) {
            std::cerr << "Error reading DB\n";
            file.close();
            return "";
        }

        auto iter = index.find(key);
        if(iter != index.end()) {
            long offset = index[key];
            // Jump directly to offset
            file.seekg(offset);
            std::string line;
            std::getline(file, line);
            size_t pos = line.find("=");
            file.close();
            if(pos == std::string::npos) {
                return "(corrupt record)";
            }
            return line.substr(pos + 1);
        } else {
            return scanGet(file, key);
        }
    }



    std::string KeyValueDB::scanGet(std::ifstream &file, const string &key) {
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
