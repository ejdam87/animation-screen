# Animation Screen

Animations on a 16×16 WS2812B LED matrix, driven by an ESP32. The ESP32 also runs a small web server, so you can switch animations from a phone or computer on the same Wi-Fi network.

## Animations

| Name | Description | Preview |
| --- | --- | --- |
| Fire | A fire image that sways and flickers, with rising sparks | _GIF coming soon_ <!-- ![Fire](docs/fire.gif) --> |
| Pulse | A circle that grows and shrinks | _GIF coming soon_ <!-- ![Pulse](docs/pulse.gif) --> |
| Rain | Falling blue drops with fading trails | _GIF coming soon_ <!-- ![Rain](docs/rain.gif) --> |

## What you need

**Hardware**

- ESP32 development board
- 16×16 WS2812B LED matrix (256 LEDs) with zigzag wiring
- 5 V power supply for the matrix; the sketch limits the LEDs to 1.5 A, and the ESP32 needs some headroom on top if it shares the supply

**Software**

- [Arduino IDE](https://www.arduino.cc/en/software) with the [ESP32 board package](https://github.com/espressif/arduino-esp32)
- [FastLED](https://github.com/FastLED/FastLED) library
- Optional, only for regenerating the fire image: Python 3 with [Pillow](https://pypi.org/project/pillow/)

## Circuit

_Schematic coming soon_
<!-- ![Circuit schematic](docs/schematic.png) -->

| Matrix | Connects to |
| --- | --- |
| DIN | ESP32 GPIO 27 |
| 5V | Power supply 5 V |
| GND | Power supply GND **and** ESP32 GND |

The code expects the first LED in the top-left corner, with the first row running left to right, the second right to left, and so on. If your matrix is wired differently, change `unzigzag()` in `animations/matrix.cpp`.

## Usage

1. Clone the repository.
2. Open `animations/animations.ino` in the Arduino IDE and enter your Wi-Fi credentials (don't commit them):

   ```cpp
   const char* WIFI_SSID = "...";
   const char* WIFI_PASS = "...";
   ```

3. Select your ESP32 board and port, then upload.
4. The matrix starts with Fire. Connecting to Wi-Fi can take up to 10 seconds, and the picture stays still until that finishes.
5. Open <http://matrix.local> on a device in the same network and tap an animation. If that address doesn't work, use the IP address that the ESP32 prints to the serial monitor (115200 baud) at startup.

### Settings

| Setting | Where | Default |
| --- | --- | --- |
| Data pin | `DATA_PIN` in `animations.ino` | 27 |
| Brightness (0–255) | `FastLED.setBrightness()` in `animations.ino` | 20 |
| Power limit | `FastLED.setMaxPowerInVoltsAndMilliamps()` in `animations.ino` | 5 V, 1500 mA |
| Frame interval | `FRAME_MS` in `animations.ino` | 16 ms (about 60 FPS) |
| Matrix size | `WIDTH` and `HEIGHT` in `matrix.h` | 16×16 (the fire image is also fixed at this size) |

## Adding an animation

1. In `animation.h`, create a class that extends `Animation`. Implement `draw(t, dt)`, where `t` is the time since the animation started and `dt` the time since the last frame, both in milliseconds. Override `start()` if it has state to reset.
2. In `animations.ino`, create an instance and add it to `entries`. Its button appears on the web page automatically.

## License

[MIT](LICENSE)
