# Electronics

Wiring verified against archived `MoodSignal_XIAO_V2.ino` (Mood Signal V2.1 Student Edition). Board labels below are XIAO silkscreen labels, not raw GPIO numbers.

| Function | XIAO label | Connection |
|---|---|---|
| LCD SCK | D5 | Display clock |
| LCD MOSI | D10 | Display data |
| LCD CS | D1 | Chip select |
| LCD DC | D2 | Data/command |
| LCD RST | D3 | Reset |
| Plus button | D4 | Button to GND |
| Minus button | D7 | Button to GND |
| LCD VCC and BL | 3V3 | Display power/backlight as documented in firmware |
| LCD GND | GND | Ground |

Buttons use `INPUT_PULLUP`; pressing a button pulls its pin to GND.

## Arduino setup

Install ESP32 board support for Seeed Studio XIAO ESP32-C3 in Arduino IDE, then install Adafruit GFX Library and Adafruit GC9A01A Library. Open `firmware/MoodSignal_XIAO_V2/MoodSignal_XIAO_V2.ino`, select the XIAO ESP32-C3 board and correct serial port, compile and upload.

## Power safety

The archived firmware does not document battery charging. Do not infer a charging schematic from this repository. Verify the exact XIAO revision, battery connector polarity, protection circuit, switch placement and charging method from manufacturer documentation before connecting a LiPo battery. Never solder directly to a LiPo cell.
