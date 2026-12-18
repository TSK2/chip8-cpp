cmake_minimum_required(VERSION 3.21)
project(chip8 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SDL2: 설치된 게 있으면 쓰고(예: macOS brew), 없으면 소스를 받아 함께 빌드한다 (처음 한 번 1~2분)
find_package(SDL2 CONFIG QUIET)
if(NOT SDL2_FOUND)
  include(FetchContent)
  set(SDL_SHARED OFF CACHE BOOL "" FORCE)
  set(SDL_STATIC ON CACHE BOOL "" FORCE)
  set(SDL_TEST OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz)
  FetchContent_MakeAvailable(SDL2)
endif()

add_executable(chip8 src/main.cpp src/chip8.cpp)

target_link_libraries(chip8 PRIVATE
  $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
  $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
)

if(MSVC)
  target_compile_options(chip8 PRIVATE /W4 /utf-8)
else()
  target_compile_options(chip8 PRIVATE -Wall -Wextra)
endif()
