//
// Created by Bhattacharjee, Shubham on 18/11/25.
//

#ifndef SEGMENTMANAGER_H
#define SEGMENTMANAGER_H
#include "src/model/Segment.h"
#include <vector>
#include <memory>


namespace getsetdb {

class SegmentManager {
private:
    std::vector<SegmentPtr> segments;
    std::string directory;

    std::string generateSegmentId();
    std::string buildSegmentPath(const std::string &id);

public:
    SegmentManager();
    SegmentManager(const std::string &dir);
    SegmentPtr getActiveSegment();
    SegmentPtr createNewSegment();
    std::vector<SegmentPtr> getAllSegments();


    bool mergeSegments();
};
typedef std::shared_ptr<SegmentManager> SegmentManagerPtr;

} // getsetdb

#endif //SEGMENTMANAGER_H
