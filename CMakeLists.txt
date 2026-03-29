cmake_minimum_required(VERSION 3.16)
project(poseidon)

set(CMAKE_CXX_STANDARD 20)

find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)
find_package(Threads REQUIRED)

find_package(asio QUIET)
if(NOT asio_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-30-2
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(asio)

  add_library(asio INTERFACE)
  target_include_directories(asio INTERFACE ${asio_SOURCE_DIR}/asio/include)
  target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
endif()

add_subdirectory(common)
add_subdirectory(joystick_interface)

find_library(PIGPIOD_IF2_LIB pigpiod_if2)
if(PIGPIOD_IF2_LIB)
  add_subdirectory(thruster_interface)
else()
  message(STATUS "pigpiod_if2 not found, skipping thruster_interface (Pi only)")
endif()
