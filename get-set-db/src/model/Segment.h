//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#ifndef SEGMENT_H
#define SEGMENT_H
#include <string>
#include <memory>
#include <unordered_map>

namespace getsetdb {
    class Segment {
    private:
        std::string segmentId;
        std::string segmentPath;
        int segmentEntryCount;
        
    public:

        std::unordered_map<std::string, long> segmentIndex;
        Segment() = default;
        Segment(const std::string segmentId, const std::string segmentPath)
            : segmentId(segmentId), segmentPath(segmentPath) {
                segmentEntryCount = 0;
            }

        std::string getSegmentId() const {
            return segmentId;
        }

        void setSegmentId(const std::string &segment_id) {
            segmentId = segment_id;
        }

        std::string getSegmentPath() const {
            return segmentPath;
        }

        void setSegmentPath(const std::string &segment_path) {
            segmentPath = segment_path;
        }

        int getSegmentEntryCount() const {
            return segmentEntryCount;
        }

        void increamentSegmentEntryCount() {
            ++segmentEntryCount;
        }

        
    };

typedef std::shared_ptr<Segment> SegmentPtr;
}

#endif //SEGMENT_H