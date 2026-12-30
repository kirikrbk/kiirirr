cmake_minimum_required(VERSION 3.20)
project(standoff2_stands CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(standoff2_stands
    src/main.cpp
    src/config/config.cpp
    src/memory/reader.cpp
    src/stands/stands.cpp
    src/esp/overlay.cpp
    src/aim/aimbot.cpp
)
target_include_directories(standoff2_stands PRIVATE src)
target_link_libraries(standoff2_stands PRIVATE
    nlohmann_json::nlohmann_json
    -ld3d11 -ldxgi -luser32
)
target_compile_options(standoff2_stands PRIVATE -O2)
target_link_options(standoff2_stands PRIVATE
    -static -static-libgcc -static-libstdc++
)
