# Studica VMXPi Drivers

Low-level C++ drivers for Studica VMXPi devices. Most developers should use
`studica_vmxpi_ros2`; this package is infrastructure for hardware plugins and
optional accessory components.

## Attribution

Portions of this package are derived from
[`Studica-Robotics/ROS2`](https://github.com/Studica-Robotics/ROS2),
licensed under Apache-2.0.

Driver sources are synced with `Studica-Robotics/ROS2` `main` at commit
`0c31344` from 2026-06-18.

## Maintainer

- Mohammad Alshamsi (`alshamsi.mohammad@gmail.com`)

## Requirements

- VMXPi library installed on the target machine.
  See the Studica VMXPi OS image/docs for installation.

## Build (Workspace)

From your workspace root:

```bash
source /opt/ros/humble/setup.bash
cd ~/studica_ws
colcon build --packages-select studica_drivers
source install/setup.bash
```

If the VMXPi library is not found, this package builds as a stub with no hardware support.
This allows simulation builds to proceed, but driver-based nodes will be skipped.

The upstream public headers now use `.hpp`. This package installs those headers and
keeps `.h` compatibility wrappers for older code.

## Safety-aware digital input reads

Use `DIO::TryGet(bool & value)` when the caller must distinguish a valid LOW
input from a VMX HAL or initialization failure. It returns `true` only after a
fresh sample and leaves `value` unchanged on failure. The legacy `DIO::Get()`
remains source-compatible and returns `false` for either LOW or failure.

Safety logic must check the `TryGet` return value. In particular, an active-low
E-stop status input cannot safely use `Get()` alone.

## Titan 2.0.5 temperature workaround

Titan firmware 2.0.5 has been observed publishing the `MCU_TEMP`
whole/hundredths payload in Fahrenheit even though existing APIs consume the
field as Celsius. The fresh-temperature API identifies exactly firmware 2.0.5
and converts that payload to Celsius before exposing it to the hardware safety
layer. Other firmware versions are not guessed; an unexpectedly high unknown
payload remains high and is rejected by the fail-safe temperature gate.

## Optional: Standalone Makefile Build

If you need a standalone driver build (outside of colcon):

```bash
make
make install
make clean
```

## Maintainer examples

Examples use a Makefile and require a VMXPi with the vendor SDK installed.
They are intended for supervised driver development, not introductory ROS 2
labs. Some examples actuate motors or outputs; inspect the source and make the
robot safe before running one.

```bash
cd examples
make
```

Available C++ examples (one per driver):

- `analog_input` -> `examples/analog_input_example/analog_input_example.cpp`
- `cobra` -> `examples/cobra_example/cobra_example.cpp`
- `dio` -> `examples/dio_example/dio_example.cpp`
- `duty_cycle_encoder` -> `examples/duty_cycle_encoder_example/duty_cycle_encoder_example.cpp`
- `encoder` -> `examples/encoder_example/encoder_example.cpp`
- `i2c` -> `examples/i2c_example/i2c_example.cpp`
- `imu` -> `examples/imu_example/imu_example.cpp`
- `light_tower` -> `examples/light_tower_example/light_tower_example.cpp`
- `parsec` -> `examples/parsec_example/parsec_example.cpp`
- `pwm` -> `examples/pwm_example/pwm_example.cpp`
- `servo` -> `examples/servo_example/continuous.cpp`, `examples/servo_example/linear.cpp`, `examples/servo_example/standard.cpp`
- `sharp` -> `examples/sharp_example/sharp_example.cpp`
- `titan_encoder` -> `examples/titan_encoder_example/titan_encoder_example.cpp`
- `titan` -> `examples/titan_example/titan_example.cpp`
- `ultrasonic` -> `examples/ultrasonic_example/ultrasonic_example.cpp`

## Run Examples

Before running examples:

```bash
cd ~/studica_ws
source install/setup.bash
```

Build all examples at once:

```bash
cd src/studica_drivers/examples
make
```

Run examples individually:

```bash
cd ~/studica_ws/src/studica_drivers/examples/<example_directory>
make
sudo ./<example_binary>
```

Parsec supports CAN and USB modes:

```bash
cd ~/studica_ws/src/studica_drivers/examples/parsec_example
make
sudo ./parsec_example can 0
./parsec_example usb /dev/ttyACM0
```

## Maintainer check

Validate the repository and example Makefiles without compiling or running any
hardware example:

```bash
bash scripts/check_repository_hygiene.sh
```

The check rejects tracked ELF binaries, editor backups, and cache files. It
also dry-runs the `all` target in every example directory. CI runs the same
command before building the ROS package.

## ROS 2 integration and time domains

Treat CAN feedback timestamps as device timestamps. They are not Unix time.
Leave controller freshness and timeout checks in their existing steady time domain.
The VMXPi ROS 2 adapter stamps `sensor_msgs/msg/BatteryState` at acquisition
and publishes the original voltage and charge fraction at 1 Hz. Rounding is
a dashboard concern. Host time synchronization belongs to Ubuntu chrony.
Monitor timestamp health through the existing ROS 2 `/diagnostics` topic.
No additional clock service or battery transport belongs in this driver.
