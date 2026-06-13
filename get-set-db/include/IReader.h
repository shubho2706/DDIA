//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#ifndef READER_H
#define READER_H
#include <string>

using namespace std;

namespace getsetdb {
    class IReader {
    public:
        virtual const std::string get(std::string &key) = 0;
        virtual ~IReader() {};
    };

}
#endif //READER_H
