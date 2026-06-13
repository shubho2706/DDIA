//
// Created by Bhattacharjee, Shubham on 16/11/25.
//

#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace getsetdb {
    class Constants {
    public:
        inline static const std::string SEGMENTS_DIRECTORY="./data/segments";
        inline static constexpr int MAX_ENTRIES_IN_SEGMENT = 10;
    };

}
#endif //CONSTANTS_H
