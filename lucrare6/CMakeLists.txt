cmake_minimum_required(VERSION 3.10)
project(Lucrare6 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# headerele sunt in include/
include_directories(include)

add_executable(lucrare6
    main.cpp
    src/Investitie.cpp
    src/Mutex.cpp
    src/Lock.cpp
    src/Buffer.cpp
)
