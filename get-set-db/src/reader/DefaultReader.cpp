//
// Created by Bhattacharjee, Shubham on 17/11/25.
//

#include "DefaultReader.h"

#include <string>
#include <fstream>

#include "src/model/Segment.h"

namespace getsetdb {

    DefaultReader::DefaultReader(SegmentManagerPtr segmentManagerPtr) {
        this->segmentManagerPtr = segmentManagerPtr;
    }

    const std::string DefaultReader::get(std::string &key) {
        std::vector<SegmentPtr> segmentList = segmentManagerPtr->getAllSegments();

        for(int i = segmentList.size() - 1; i >= 0; --i) {
            auto iter = segmentList[i]->segmentIndex.find(key);
            
            if(iter != segmentList[i]->segmentIndex.end()) {
                ifstream file(segmentList[i]->getSegmentPath());
                std::string value = get(file, key, iter->second);
                if(value != "") {
                    file.close();
                    return value;
                }

                // if the index was not present, then do a scan of the file:
                return get(file, key);
                file.close();
            }
        }
    }

    const std::string DefaultReader::get(ifstream &file, std::string &key) {
        string line, value = "";
        while (getline(file, line)) {
            size_t posi = line.find('=');
            if (posi != string::npos) {
                string k = line.substr(0, posi);
                string v = line.substr(posi + 1);
                if (k == key)
                    value = v;  // last occurrence wins
            }
        }
    }

    const std::string DefaultReader::get(ifstream &file, std::string &key, long offset) {
        string line, value = "";

        file.seekg(offset);
        std::getline(file, line);

        size_t posi = line.find("=");
        if(posi == std::string::npos) {
            return "(corrupt record)";
        }
        return line.substr(posi + 1);
    }
}
