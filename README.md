# Poseidon

Control system for a dual-thruster marine vessel. A joystick interface reads PS5 controller input and sends thrust commands over UDP to a thruster interface running on a Raspberry Pi, which drives ESCs via pigpio.

## Project structure

```
poseidon/
├── common/              # Shared types (header-only library)
│   └── types.hpp
├── joystick_interface/  # Reads PS5 controller, sends UDP commands
│   └── src/
├── thruster_interface/  # Receives UDP commands, drives ESCs via pigpio
│   └── src/
```

## Dependencies

- CMake >= 3.16
- C++20 compiler
- [SDL2](https://www.libsdl.org/) (joystick_interface)
- [spdlog](https://github.com/gabime/spdlog) + [fmt](https://github.com/fmtlib/fmt)
- [pigpiod_if2](https://abyz.me.uk/rpi/pigpio/) (thruster_interface, Raspberry Pi only)
- [asio](https://think-async.com/Asio/) (fetched automatically if not found)

## Building

Configure and build all targets:

```bash
cmake -B build
cmake --build build
```

Build a specific target only:

```bash
cmake --build build --target joystick_interface
cmake --build build --target thruster_interface
```

## Running

### Joystick interface (laptop/desktop)

Pair your PS5 controller via Bluetooth, then:

```bash
./build/joystick_interface/joystick_interface
```

### Thruster interface (Raspberry Pi)

Make sure the pigpio daemon is running (`sudo pigpiod`), then:

```bash
./build/thruster_interface/thruster_interface
```

### Debug logging

Both executables support runtime log levels via the `SPDLOG_LEVEL` environment variable:

```bash
SPDLOG_LEVEL=debug ./build/joystick_interface/joystick_interface
SPDLOG_LEVEL=debug ./build/thruster_interface/thruster_interface
```

## Network

The joystick interface sends `ActuatorCommands` structs over UDP to the thruster interface.

- Default port: `12345`
- Default target IP: `192.168.39.158` (configured in `joystick_interface/src/joystick_interface.hpp`)

## Practical
to ssh when on inside network: 
```bash
ssh andeshog@10.0.0.240
```
and field network 
```bash
ssh andeshog@192.168.0.12
```

use nmcli to configure when connected
```
