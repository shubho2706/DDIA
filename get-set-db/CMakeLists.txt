cmake_minimum_required(VERSION 3.26)
project(get_set_db)

set(CMAKE_CXX_STANDARD 20)

include_directories(
        ./
        include/
)

add_executable(get_set_db
        main.cpp
        include/Constants.h
        src/model/Segment.h
        include/IWriter.h
        include/IReader.h
        src/model/Index.cpp
        src/model/Index.h
        src/writer/DefaultWriter.h
        src/reader/DefaultReader.h
        src/reader/DefaultReader.cpp
        src/writer/DefaultWriter.cpp
        src/model/IndexEntry.cpp
        src/model/IndexEntry.h
        src/segmentmanager/SegmentManager.cpp
        src/segmentmanager/SegmentManager.h
)
