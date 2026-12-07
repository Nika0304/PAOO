# biblioteca statica (.a) cu toate clasele aplicatiei
add_library(biblioteca STATIC
    src/Publicatie.cpp
    src/Carte.cpp
    src/Revista.cpp
    src/Raft.cpp
    src/util.cpp
)

# header-ele sunt in inc/ ; PUBLIC = le vede si cine face link cu biblioteca (app)
# in cod se includ ca <biblioteca/Carte.hpp>
target_include_directories(biblioteca PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/inc)

# toate avertismentele, ca sa prindem greseli
target_compile_options(biblioteca PRIVATE -Wall -Wextra)
