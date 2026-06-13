//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#ifndef WRITER_H
#define WRITER_H
using namespace std;

namespace getsetdb {
    class IWriter {
    public:
        virtual void put(std::string &key, std::string &value) = 0;
        virtual ~IWriter() {}
    };

}
#endif //WRITER_H
