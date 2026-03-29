find_package(spdlog REQUIRED)
find_package(fmt REQUIRED)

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

find_package(SDL2 REQUIRED)
find_package(Threads REQUIRED)

add_executable(joystick_interface src/joystick_interface.cpp)
target_compile_definitions(joystick_interface PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
target_link_libraries(joystick_interface PRIVATE common asio Threads::Threads SDL2::SDL2 spdlog::spdlog fmt::fmt)
