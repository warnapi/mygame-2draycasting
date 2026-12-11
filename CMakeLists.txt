cmake_minimum_required(VERSION 3.25)
project(person_games)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SFML_STATIC_LIBRARIES TRUE)

set(SFML_DIR "J:/games/lib/SFML64/SFML-3.1.0/lib/cmake/SFML")

find_package(SFML 3.1 COMPONENTS Graphics Window System REQUIRED)

add_subdirectory(udp-lib)
add_subdirectory(shared-lib)

add_subdirectory(projects/client)
add_subdirectory(projects/server)

target_link_libraries(client_app PUBLIC SFML::Graphics SFML::Window SFML::System)