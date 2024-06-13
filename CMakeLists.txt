cmake_minimum_required(VERSION 3.26)
project(snake)

add_compile_options(-Wall -Wextra -pedantic -Werror=return-type -Werror=parentheses -Werror=vla -Werror=array-bounds -Wcast-qual -Wmaybe-uninitialized)

find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

IF (WIN32)
    # Include local sfml cmake config
    set(SFML_DIR "C:/lib/SFML-2.5.1/lib/cmake/SFML")
    # Link sfml statically (Optional)
    set(SFML_STATIC_LIBRARIES TRUE)
ENDIF()

set(CMAKE_CXX_STANDARD 17)

add_executable(snake SnakeMain.cpp
        SnakeModel.cpp
        SnakeModel.h
        SnakeView.cpp
        SnakeView.h
        SnakeController.cpp
        SnakeController.h
        SnakeManager.cpp
        SnakeManager.h)

target_link_libraries(snake sfml-graphics)