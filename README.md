# Mood Signal

A tangible interface for emotional self-expression through embedded electronics, interaction design and making. Developed by Megan Ammari for the Arduino AI Makers Lab, delivered in collaboration with Casa da Educação through Erasmus+ in Lisbon, December 2026.

Two buttons let a person choose among 25 named expressions. A round display changes its color and expression in response. The device runs locally; it does not infer a person's emotional state or use a trained AI model. The learning context connects AI-assisted design with an inspectable physical system.

## Physical prototype

<img src="media/assembled-prototype.webp" alt="Assembled gold 3D-printed Mood Signal prototype with the round display switched off" width="440">

Assembled gold prototype, photographed with the display off.

## Interaction design

![Mood Signal V2.1: 25 selectable facial expressions, reconstructed from the firmware](media/expressions-v2-1.webp)

The user selects their own expression rather than having the device infer it. The scale is a design convention, not a validated psychological measurement.

## Prototype development

<img src="media/enclosure-and-display.webp" alt="Open gold enclosure with round display and perfboard" width="330"> <img src="media/internal-electronics.webp" alt="Internal XIAO ESP32-C3, perfboard, wires and 500 mAh LiPo cell" width="330">

The assembly photographs document the transition from [early loose wiring](media/early-wiring-prototype.webp) to a compact perfboard inside a printed enclosure.

The [trial perfboard cut map](media/trial-perfboard-cut-map.webp) is an approximate layout, not a verified cutting or wiring template. Dry-fit components before soldering.

The [slicer screenshot](media/slicer-reference.webp) records one setup: Anycubic Kobra S1, 0.4 mm nozzle, PLA, 0.28 mm layer-height preset, automatic tree supports with a 40° threshold and build-plate-only supports. Settings are a historical reference, not a universal print profile. Printable combined and separated enclosure STL files are in [`fabrication/`](fabrication/).

## Hardware

- Seeed Studio XIAO ESP32-C3
- Waveshare 1.28-inch round GC9A01 LCD (240 × 240)
- Two momentary buttons
- Appropriate 3.3 V connections and common ground
- 500 mAh, 3.7 V LiPo cell (prototype), power switch, perfboard and printed enclosure

The archived V2.1 sketch defines these **board pin labels** (not raw GPIO numbers):

| Connection | XIAO label |
|---|---|
| LCD SCK | D5 |
| LCD MOSI | D10 |
| LCD CS | D1 |
| LCD DC | D2 |
| LCD RST | D3 |
| Plus button | D4 |
| Minus button | D7 |

The source specifies LCD VCC and BL to 3V3, LCD GND to GND, and each button between its respective input and GND. Confirm the exact board and module pinouts before powering a new build. Battery integration requires appropriate protection, insulation and charging arrangements; the complete power schematic is not yet verified.

## Firmware

Open `firmware/MoodSignal_XIAO_V2/MoodSignal_XIAO_V2.ino` in Arduino IDE. Select the XIAO ESP32-C3 board and install Adafruit GFX and Adafruit GC9A01A using Library Manager. Note that Arduino board package and library versions were not recorded in the source.

The sketch initializes hardware SPI, displays one of the expressions, and uses two active-low buttons with internal pull-ups and a 200 ms debounce interval. The Serial Monitor runs at 115200 baud.

## Reproduction checklist

- Confirm the exact XIAO board and LCD module.
- Compile with the installed ESP32 board package and dependencies; record their versions.
- Test the display and each button on the physical board.
- Verify that button presses advance or retreat through the available expressions, including the end limits.
- Inspect the behavior of held and simultaneous buttons; document any limitations.
- Confirm the displayed expression matches the serial output.

## Status

Original V2.1 student-edition firmware recovered from the project archive, unchanged. This draft has not been freshly compiled or tested on hardware. Commercial instructional materials and identifiable student photographs are not included. Fabrication files and assembly documentation are included; demonstration media is deferred.

[meganammari.com](https://meganammari.com)


## Build documentation

- [Bill of materials](hardware/bill-of-materials.md)
- [Electronics and wiring](hardware/electronics.md)
- [Assembly guide](docs/assembly.md)
- [Fabrication files and inspection notes](fabrication/README.md)
- [Development log](docs/development-log.md)

## Licensing

Selective licensing applies; see [LICENSE](LICENSE). Original firmware is MIT. Original enclosure design and STL files are CC BY-NC 4.0. Original technical documentation is CC BY 4.0. Photography, branding, commercial teaching materials and curriculum are all rights reserved. For commercial or institutional use beyond these licences, contact Megan Ammari via [meganammari.com](https://meganammari.com).
