find_package(SDL2 REQUIRED)

add_executable(joystick_interface src/joystick_interface.cpp)
target_include_directories(joystick_interface PRIVATE ${ASIO_INCLUDE_DIR})
target_compile_definitions(joystick_interface PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
target_link_libraries(joystick_interface PRIVATE common Threads::Threads SDL2::SDL2 spdlog::spdlog fmt::fmt)
