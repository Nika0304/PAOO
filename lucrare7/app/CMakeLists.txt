# executabilul aplicatiei demonstrative
add_executable(app src/main.cpp)

# legam biblioteca; prin ea primim automat si calea catre header-e
target_link_libraries(app PRIVATE biblioteca)

target_compile_options(app PRIVATE -Wall -Wextra)
