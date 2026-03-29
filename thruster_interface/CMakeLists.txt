add_executable(thruster_interface src/thruster_interface.cpp)
target_include_directories(thruster_interface PRIVATE ${ASIO_INCLUDE_DIR})
target_compile_definitions(thruster_interface PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
target_link_libraries(thruster_interface PRIVATE common ${PIGPIOD_IF2_LIB} Threads::Threads spdlog::spdlog fmt::fmt)
