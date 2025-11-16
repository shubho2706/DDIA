#ifndef KEYVALUEDB_H
#define KEYVALUEDB_H

#include <string>

namespace getsetdb {

    class KeyValueDB {
    private:
        std::string fileName;

    public:
        KeyValueDB(const std::string &fName);

        void set(const std::string &key, const std::string &value);

        std::string get(const std::string &key);
    };

} // namespace getsetdb

#endif
