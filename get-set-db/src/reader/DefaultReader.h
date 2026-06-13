//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#include "include/IReader.h"
#include "src/segmentmanager/SegmentManager.h"

namespace getsetdb {

    class DefaultReader : public IReader {
    public:
        DefaultReader();
        DefaultReader(SegmentManagerPtr segmentManagerPtr);
        const std::string get(std::string &key) override;

    private:
        SegmentManagerPtr segmentManagerPtr;
        const std::string get(ifstream &file, std::string &key);
        const std::string get(ifstream &file, std::string &key, long offset);
    };
}
