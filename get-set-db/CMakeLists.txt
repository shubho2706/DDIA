cmake_minimum_required(VERSION 3.26)
project(get_set_db)

set(CMAKE_CXX_STANDARD 17)

add_executable(get_set_db
        main.cpp
        KeyValueDB.cpp
)
