#ifndef KEYVALUEDB_H
#define KEYVALUEDB_H

#include <string>
#include <unordered_map>

namespace getsetdb {

    class KeyValueDB {
    private:
        std::string fileName;
        std::unordered_map<std::string, long> index;
        std::string scanGet(std::ifstream &file, const std::string &key);

    public:
        KeyValueDB(const std::string &fName);

        void set(const std::string &key, const std::string &value);

        std::string get(const std::string &key);
    };

} // namespace getsetdb

#endif // KEYVALUEDB_H
