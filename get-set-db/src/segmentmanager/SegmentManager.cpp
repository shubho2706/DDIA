//
// Created by Bhattacharjee, Shubham on 18/11/25.
//

#include "SegmentManager.h"
#include "Constants.h"

#include <sstream>
#include <iostream>
#include <unordered_set>
#include <fstream>
#include <sys/stat.h>


using namespace std;

namespace getsetdb {
    SegmentManager::SegmentManager(): SegmentManager(Constants::SEGMENTS_DIRECTORY) {}

    SegmentManager::SegmentManager(const std::string &dir): directory(dir) {
        system(("mkdir -p " + directory).c_str());
        createNewSegment();
    }

    std::string SegmentManager::generateSegmentId() {
        int id = segments.size() + 1;
        std::ostringstream oss;
        oss << "segment_" << id;
        return oss.str();
    }

    std::string SegmentManager::buildSegmentPath(const std::string &id) {
        return directory +"/" + id +".db";
    }

    SegmentPtr SegmentManager::createNewSegment() {
        std::string segmentId = generateSegmentId();
        std::string segmentPath = buildSegmentPath(segmentId);

        SegmentPtr segmentPtr = std::make_shared<Segment>(segmentId, segmentPath);
        segments.push_back(segmentPtr);
        return segmentPtr;
    }

    SegmentPtr SegmentManager::getActiveSegment() {
        return segments.back();
    }

    std::vector<SegmentPtr> SegmentManager::getAllSegments() {
        return segments;
    }

    // For now, ASSUME: No R/W while the merge is happening.
    bool SegmentManager::mergeSegments() {
        cout << "[MERGE] Starting merge of " << segments.size() << " segments\n";

        std::unordered_set<std::string> keysProcessed;
        std::unordered_set<std::string> failedKeys;

        // Create a new segment and add to the list
        std::vector<SegmentPtr> newSegments;
        SegmentPtr newSegmentPtr = createNewSegment();
        newSegments.push_back(newSegmentPtr);
        cout << "[MERGE] Created new segment: " << newSegmentPtr->getSegmentId() << "\n";

        ofstream newSegmentFile(newSegmentPtr->getSegmentPath(), ios::app);
        if(! newSegmentFile) {
            cerr << "[MERGE] ERROR: Cannot open new segment file for writing\n";
            return false;
        }

        // Iterate over the segments in opposite direction
        for(int i = segments.size() - 1; i >= 0; --i) {
            
            SegmentPtr oldSegmentPtr = segments[i];
            cout << "[MERGE] Processing segment " << oldSegmentPtr->getSegmentId() 
                 << " (" << oldSegmentPtr->segmentIndex.size() << " keys)\n";
            // open the old segment file
            ifstream oldSegmentFile(oldSegmentPtr->getSegmentPath());

            // iterate over all the keys inside the segment
            for(auto iter = oldSegmentPtr->segmentIndex.begin(); 
                    iter != oldSegmentPtr->segmentIndex.end(); ++iter) {
                
                std::string key = iter->first;
                if(keysProcessed.find(key) != keysProcessed.end()) {
                    cout << "[MERGE]   Skipping duplicate key: " << key << "\n";
                    continue;
                }
                
                keysProcessed.insert(key);
                long oldOffset = iter->second;

                oldSegmentFile.seekg(oldOffset);

                // read the value against the key
                std::string line;
                getline(oldSegmentFile, line);
                
                size_t posi = line.find("=");
                if(posi == std::string::npos) {
                    cout << "[MERGE]   CORRUPT record for key: " << key << "\n";
                    // TODO add to failedKeys
                } else {
                    std::string value = line.substr(posi + 1);
                    cout << "[MERGE]   Writing key=" << key << " value=" << value << "\n";
                    if(newSegmentPtr->getSegmentEntryCount() >= Constants::MAX_ENTRIES_IN_SEGMENT) {
                        cout << "[MERGE] Segment full, rolling over to new segment\n";
                        newSegmentFile.close();
                        newSegmentPtr = createNewSegment();
                        newSegments.push_back(newSegmentPtr);
                        newSegmentFile.open(newSegmentPtr->getSegmentPath(), ios::app);
                        if(! newSegmentFile) {
                            cerr << "[MERGE] ERROR: Cannot open new segment file\n";
                            return false;
                        }
                        cout << "[MERGE] New segment: " << newSegmentPtr->getSegmentId() << "\n";
                    }
                    
                    long newOffset = newSegmentFile.tellp();
                    newSegmentFile << key << "=" << value << "\n";
                    newSegmentPtr->segmentIndex[key] = newOffset;
                    newSegmentPtr->increamentSegmentEntryCount();
                }
            }   
        }

        cout << "[MERGE] Complete. " << keysProcessed.size() << " unique keys in " 
             << newSegments.size() << " new segments (was " << segments.size() << " segments)\n";
        segments = std::move(newSegments);
        return true;
    }
} // getsetdb