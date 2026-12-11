add_library(shared-lib STATIC
        src/map.cpp
)

target_include_directories(shared-lib PUBLIC include)