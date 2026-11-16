# Foyer Sensor (ESP32 Cat Detector)

This project runs on an ESP32. It uses two TF-Luna distance sensors to tell a cat from a human in a hallway. When a cat is detected, a buzzer sounds and an ntfy alert is sent.

## Requirements

- PlatformIO Core (`pio` command) or the PlatformIO IDE extension for VS Code
- An ESP32 development board (default board: `esp32dev`)
- A USB cable to connect the ESP32 to your computer

## One-time setup

1. Install PlatformIO Core:

   ```bash
   pip install platformio
   ```

   Or install the PlatformIO extension in VS Code.

2. Create your secrets file:

   ```bash
   cp include/secrets.h.example include/secrets.h
   ```

3. Edit `include/secrets.h`. Set your Wi-Fi name, Wi-Fi password, ntfy URL, and topic.

   Note: `include/secrets.h` is ignored by git. Do not commit it.

4. Check `platformio.ini`. Change the board line if your board is not `esp32dev`:

   ```ini
   [env:esp32dev]
   platform = espressif32
   board = esp32dev
   framework = arduino
   monitor_speed = 115200
   ```

## Build

From the project root folder:

```bash
pio run
```

This compiles the code. The build files go to the `.pio/` folder.

## Deploy (upload to the ESP32)

1. Connect the ESP32 to your computer with a USB cable.

2. Find the serial port:

   ```bash
   pio device list
   ```

   On Linux the port looks like `/dev/ttyUSB0` or `/dev/ttyACM0`.
   On macOS it looks like `/dev/cu.usbserial-XXXX`.
   On Windows it looks like `COM3`.

3. Upload the firmware:

   ```bash
   pio run -t upload
   ```

   If PlatformIO does not find the port, set it yourself:

   ```bash
   pio run -t upload --upload-port /dev/ttyUSB0
   ```

   Or add it to `platformio.ini`:

   ```ini
   upload_port = /dev/ttyUSB0
   ```

## Serial monitor

Open the serial monitor to see debug output at 115200 baud:

```bash
pio device monitor
```

Exit the monitor with `Ctrl+C`.

Tip: you can build, upload, and open the monitor in one step:

```bash
pio run -t upload -t monitor
```

## Other useful commands

| Task | Command |
| --- | --- |
| Build only | `pio run` |
| Upload only | `pio run -t upload` |
| Monitor only | `pio device monitor` |
| List serial ports | `pio device list` |
| Remove build files | `pio run -t clean` |
| Rebuild from clean | `pio run -t clean && pio run` |

## Project layout

```
platformio.ini      PlatformIO project settings
src/main.cpp        Main sketch: sensors, state machine, buzzer
src/net.cpp         Wi-Fi, HTTP endpoints, ntfy alerts
include/net.h       Network header
include/secrets.h   Your Wi-Fi and ntfy values (not in git)
include/secrets.h.example   Template for secrets.h
```

## Wiring summary

- Low sensor (cat height): ESP32 pins 16 (RX) and 17 (TX)
- High sensor (human height): ESP32 pins 4 (RX) and 5 (TX)
- Buzzer: ESP32 GPIO 25
- Silence button: ESP32 GPIO 27 (uses internal pull-up)

See the comment block at the top of `src/main.cpp` for full wiring details.

## Network control

- `POST http://<esp32-ip>/reset` - silence the alarm
- `GET http://<esp32-ip>/status` - JSON state

Give the ESP32 a fixed IP or a DHCP reservation on your router, and set `DEVICE_URL` in `include/secrets.h`.
