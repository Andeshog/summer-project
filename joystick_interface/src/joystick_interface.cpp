#include <spdlog/spdlog.h>
#include <spdlog/cfg/env.h>
#include "joystick_interface.hpp"
#include <SDL.h>
#include <asio.hpp>

using namespace poseidon::joystick_interface;

static constexpr double JOYSTICK_MAX = 32767.0;

int main(int argc, char* argv[])
{
  spdlog::cfg::load_env_levels();

  std::string target_ip{default_ip};
  uint16_t target_port = default_port;

  if (argc >= 2) target_ip = argv[1];
  if (argc >= 3) target_port = static_cast<uint16_t>(std::stoi(argv[2]));

  if (SDL_Init(SDL_INIT_GAMECONTROLLER) < 0) {
    SPDLOG_ERROR("SDL_Init failed: {}", SDL_GetError());
    return 1;
  }

  SDL_GameController* controller = nullptr;
  SPDLOG_INFO("Looking for a game controller...");

  for (int i = 0; i < SDL_NumJoysticks(); ++i) {
    if (SDL_IsGameController(i)) {
      controller = SDL_GameControllerOpen(i);
      if (controller) {
        SPDLOG_INFO("Found controller: {}", SDL_GameControllerName(controller));
        break;
      }
    }
  }

  if (!controller) {
    SPDLOG_ERROR("No game controller found. Is your PS5 controller paired via Bluetooth?");
    SDL_Quit();
    return 1;
  }

  try {
    asio::io_context io_context;
    asio::ip::udp::socket socket(io_context, asio::ip::udp::v4());

    const asio::ip::udp::endpoint remote_endpoint(
        asio::ip::make_address(target_ip), target_port);

    SPDLOG_INFO("Sending controller input to {}:{}",
                remote_endpoint.address().to_string(), remote_endpoint.port());
    SPDLOG_INFO("Press Ctrl+C to quit.");

    bool running = true;
    while (running) {
      SDL_Event event;
      while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
          running = false;
        }
      }

      double surge_normalized = apply_deadband(SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY) / JOYSTICK_MAX);
      double yaw_normalized = apply_deadband(SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_RIGHTX) / JOYSTICK_MAX);

      types::LoadVector tau{
          .surge_force = surge_normalized * surge_gain,
          .yaw_moment = yaw_normalized * yaw_gain,
      };

      types::ActuatorCommands cmds = calculate_thrust(tau);
      SPDLOG_DEBUG("port_cmd={:.3f} stb_cmd={:.3f}", cmds.port_cmd, cmds.std_cmd);
      socket.send_to(asio::buffer(&cmds, sizeof(cmds)), remote_endpoint);
      SDL_Delay(16); // ~60 Hz
    }

  } catch (const std::exception& e) {
    SPDLOG_ERROR("Error: {}", e.what());
    SDL_GameControllerClose(controller);
    SDL_Quit();
    return 1;
  }

  SDL_GameControllerClose(controller);
  SDL_Quit();
  return 0;
}
