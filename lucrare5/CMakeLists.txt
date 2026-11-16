cmake_minimum_required(VERSION 3.10)
project(Lucrare5 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# headerele sunt in include/
include_directories(include)

add_executable(lucrare5
    main.cpp
    src/Document.cpp
    src/DocumentNaiv.cpp
    src/Client.cpp
    src/ClientPremium.cpp
)
