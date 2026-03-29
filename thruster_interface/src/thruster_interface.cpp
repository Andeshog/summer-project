#include <spdlog/spdlog.h>
#include <spdlog/cfg/env.h>
#include "thruster_interface.hpp"
#include <asio.hpp>
#include <pigpiod_if2.h>
#include <csignal>
#include <cstring>
#include <atomic>
#include <chrono>
#include <thread>

using namespace poseidon::thruster_interface;

static std::atomic<bool> running{true};

static void signal_handler(int) { running = false; }

static void send_pwm(int pi, PwmOutput pwm)
{
    set_servo_pulsewidth(pi, pin_left, pwm.left);
    set_servo_pulsewidth(pi, pin_right, pwm.right);
}

int main(int argc, char* argv[])
{
    if (argc >= 2 && (std::strcmp(argv[1], "--help") == 0 || std::strcmp(argv[1], "-h") == 0)) {
        fmt::print("Usage: thruster_interface\n"
                   "  Listens on UDP port {} for ActuatorCommands.\n"
                   "  Pins: left={}, right={}\n"
                   "  PWM range: [{}, {}], idle={}\n"
                   "\nEnvironment:\n"
                   "  SPDLOG_LEVEL=debug  Enable debug logging\n"
                   "\nWatchdog idles thrusters after 2s of no commands.\n",
                   port, pin_left, pin_right, pwm_min, pwm_max, idle_pwm);
        return 0;
    }

    spdlog::cfg::load_env_levels();
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    int pi = pigpio_start(nullptr, nullptr);
    if (pi < 0) {
        SPDLOG_ERROR("Could not connect to pigpio daemon: {}", strerror(errno));
        return 1;
    }

    // Arm ESCs
    PwmOutput idle{idle_pwm, idle_pwm};
    send_pwm(pi, idle);
    SPDLOG_INFO("ESCs armed (idle PWM {})", idle_pwm);

    try {
        asio::io_context io_context;
        asio::ip::udp::socket socket(io_context,
            asio::ip::udp::endpoint(asio::ip::udp::v4(), port));
        socket.non_blocking(true);

        SPDLOG_INFO("Listening for commands on UDP port {}", port);

        using clock = std::chrono::steady_clock;
        constexpr auto watchdog_timeout = std::chrono::seconds(2);
        auto last_received = clock::now();
        bool watchdog_triggered = false;

        types::ActuatorCommands cmds{};
        asio::ip::udp::endpoint sender;

        while (running) {
            asio::error_code ec;
            size_t len = socket.receive_from(
                asio::buffer(&cmds, sizeof(cmds)), sender, 0, ec);

            if (!ec && len == sizeof(cmds)) {
                PwmOutput pwm = commands_to_pwm(cmds);
                send_pwm(pi, pwm);
                SPDLOG_DEBUG("port_cmd={:.3f} stb_cmd={:.3f} -> PWM left={} right={}",
                             cmds.port_cmd, cmds.stb_cmd, pwm.left, pwm.right);
                last_received = clock::now();
                watchdog_triggered = false;
            }

            if (!watchdog_triggered &&
                clock::now() - last_received > watchdog_timeout) {
                send_pwm(pi, idle);
                watchdog_triggered = true;
                SPDLOG_WARN("Watchdog triggered, thrusters set to idle");
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

    } catch (const std::exception& e) {
        SPDLOG_ERROR("Error: {}", e.what());
    }

    // Cleanup: idle thrusters and stop pigpio
    send_pwm(pi, idle);
    pigpio_stop(pi);
    SPDLOG_INFO("Shutdown complete");
    return 0;
}
