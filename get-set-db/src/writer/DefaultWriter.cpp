//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#include "DefaultWriter.h"
#include "Constants.h"
#include <fstream>
#include <iostream>

using namespace std;

namespace getsetdb {

    DefaultWriter::DefaultWriter(SegmentManagerPtr segmentManagerPtr) {
        this->segmentManagerPtr = segmentManagerPtr;
    }

    void DefaultWriter::put(std::string &key, std::string &value) {
        SegmentPtr activeSegment = segmentManagerPtr->getActiveSegment();
        if(activeSegment->getSegmentEntryCount() >= Constants::MAX_ENTRIES_IN_SEGMENT) {
            activeSegment = segmentManagerPtr->createNewSegment();
        }

        // TODO: use fsync
        ofstream file(activeSegment->getSegmentPath(), ios::app);
        if (!file) {
            cerr << "Error opening file for writing\n";
            return;
        }        
        long offset = file.tellp();
        file << key << "=" << value << "\n";
        file.close();
        activeSegment->increamentSegmentEntryCount();
        activeSegment->segmentIndex[key] = offset;

    }

}
