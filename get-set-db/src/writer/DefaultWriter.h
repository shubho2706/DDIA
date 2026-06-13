//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#include <string>
#include "include/IWriter.h"
#include "src/segmentmanager/SegmentManager.h"

namespace getsetdb {

    class DefaultWriter : public IWriter {
    public:
        DefaultWriter();
        DefaultWriter(SegmentManagerPtr segmentManagerPtr);
        virtual void put(std::string &key, std::string &value) override;

    private:
        SegmentManagerPtr segmentManagerPtr;
    };
}
