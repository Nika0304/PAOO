cmake_minimum_required(VERSION 3.10)

# numele proiectului
project(TemaPAOO)

# folosim C++17 (avem nevoie de namespace-uri imbricate: biblioteca::util)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# proiectul e impartit in doua parti, fiecare cu CMakeLists.txt propriu:
#   biblioteca/ -> biblioteca statica cu clasele
#   app/        -> executabilul care foloseste biblioteca
add_subdirectory(biblioteca)
add_subdirectory(app)
