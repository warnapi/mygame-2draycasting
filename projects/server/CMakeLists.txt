add_executable(server_app
        src/main.cpp
)
target_include_directories(server_app PRIVATE include)

target_link_libraries(server_app PRIVATE udp-lib)

target_link_libraries(server_app PRIVATE shared-lib)