cmake_minimum_required(VERSION 3.26)
project(get_set_db)

option(GETSETDB_BUILD_TESTS "Build tests" OFF)

set(CMAKE_CXX_STANDARD 20)

include_directories(
        ./
        include/
)

# Core library (all sources except main.cpp)
add_library(get_set_db_lib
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

add_executable(get_set_db
        main.cpp
)

target_link_libraries(get_set_db PRIVATE get_set_db_lib)

if(GETSETDB_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    # Prevent overriding the parent project's compiler/linker settings on Windows
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    file(GLOB TEST_SOURCES tests/*.cpp)

    add_executable(getsetdb_tests ${TEST_SOURCES})

    target_include_directories(getsetdb_tests PRIVATE
        ./
        include/
    )

    target_link_libraries(getsetdb_tests PRIVATE
        get_set_db_lib
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(getsetdb_tests)
endif()
