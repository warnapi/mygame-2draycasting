add_executable(client_app
        src/main.cpp
        src/game.cpp
        src/CameraRender.cpp
        src/miniMapRender.cpp
)
target_include_directories(client_app PRIVATE include)

target_link_libraries(client_app PRIVATE udp-lib)

target_link_libraries(client_app PRIVATE shared-lib)