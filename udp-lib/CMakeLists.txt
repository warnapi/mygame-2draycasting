
add_library(udp-lib STATIC
        src/UDPTransport.cpp
        src/player.cpp
)

target_include_directories(udp-lib PUBLIC include)

target_link_libraries(udp-lib PRIVATE shared-lib)

find_package(Threads REQUIRED)

target_link_libraries(udp-lib PUBLIC
        ws2_32
        Threads::Threads
)