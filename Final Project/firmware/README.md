# Heart electronics and firmware

Demi Hu wrote the firmware. Her `heart2.ino` ran at the showcase and removed the repeated motor starts and stops that had caused brownouts. The connections and steps below describe the [archived sensing sketch](frankensteinheart/frankensteinheart.ino). [Pinned sensing sketch](https://github.com/bydemihu/Interactive-Lab-Hub/blob/9e04b542281b3d916cab94a5e6a3b58041d1b38d/Final/frankensteinheart/frankensteinheart.ino) · [Demi’s code archive](https://github.com/bydemihu/Interactive-Lab-Hub/tree/Fall2026/Final).

## Connections in the archived sketch

| Component | Configuration |
|---|---|
| DRV8833 channel A | AIN1 → GPIO 5, AIN2 → GPIO 6. The sketch reverses this motor’s direction. |
| DRV8833 channel B | BIN1 → GPIO 10, BIN2 → GPIO 9. |
| Pan servo | GPIO 11. The sketch commands angles from 0° to 120°, with 60° as center. |
| AMG8833 | Shared I²C bus. The sketch tries address `0x69`, then `0x68`. |
| SSD1306 OLED | Shared I²C bus at `0x3C`. The sketch configures 128×32 and rotates the image 180°. |

Use the board’s default SDA and SCL pins. The sketch prints their GPIO numbers at startup. The [team wiring diagram](../media/frankenstein-wiring.png) labels the display 128×64, so check the actual panel and final power connections against the bench build. The table records software assignments. Verify the board model, display size, power distribution, and driver enable connection on the physical robot.

## Setup and test

1. Open the sketch in Arduino IDE and select the ESP32 board used for the build. Use an Arduino-ESP32 core with the pin-based `ledcAttach` API. Install Adafruit AMG88xx, Adafruit GFX Library, and Adafruit SSD1306 through Library Manager. `WiFi` and `Wire` come with the board core. The exact board and library versions used at the presentation are unrecorded here.
2. Hold the chassis on a stable support with the feet clear for the first powered check. Use the Serial Monitor at **115200 baud**. Send `s` to disable driving and check that the camera pans, reports temperatures, and draws a thermal panorama if the OLED is connected. Driving starts enabled on reset, so send `s` again after a restart.
3. Move a warm target to either side of the sensor and check the reported angle. The scan compares the peak of the four center pixels at each angle. The archived sketch accepts a target above **22 °C** and logs the angle. It stops the motors while scanning.
4. With a clear, level test area, send `g` to resume. The archived sketch waits for a new scan and then steers with differential motor speed for up to **two seconds** per walking burst. Compare left, center, and right targets across separate scans. Send `s` to stop driving.

The sketch also attempts a Wi-Fi connection and logs its status. The thermal scanning and driving loop continues without a Wi-Fi connection.
