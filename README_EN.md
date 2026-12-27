**English** | [简体中文](README.md)

# Portable Variable DC Power Supply

Watch the project demo video: [https://www.bilibili.com/video/BV1dV4y1T732/](https://www.bilibili.com/video/BV1dV4y1T732/)

### Project Overview

Conventional benchtop digital power supplies are bulky and require mains power, making them inconvenient for travel or fieldwork. I built this portable, battery-powered adjustable DC power supply—about the size of a power bank—with a built-in lithium battery and full voltage/current regulation.

**Key Features:**

1. Continuously adjustable output voltage: `0.70 V – 22.00 V`, measured maximum ripple of `100 mV` at 22 V output.
2. Continuously adjustable output current: `0.001 A – 2.000 A`. Automatically switches from constant-voltage (CV) to constant-current (CC) mode when load current exceeds the limit.
3. 5-level adjustable backlight brightness; displays real-time voltage, current, power, and more.
4. Four physical buttons to adjust output voltage, current limit, backlight level, and output on/off.
5. USB Type-C charging port with up to `1.5 A` charging current; supports pass-through (charge while discharging).
6. Spring-clamp push terminals for quick, tool-free output wiring.
7. Measured standby draw of `0.5 mA`—paired with an 8000 mAh battery, theoretical standby time reaches ~1.8 years.

### Hardware Architecture

The hardware consists of a custom PCB, LCD module, lithium battery, 3D-printed enclosure, screws, and standoffs.

**PCB:**

![PCB Front View](4.Images/en/pcb_front.jpg)

![PCB Back View](4.Images/en/pcb_back.jpg)

**LCD Display:**

Monochrome dot-matrix LCD with `128 × 64` resolution, consisting of two parts: [LCD panel](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.6c012e8dXCnkcR&id=526993827339&_u=g7t9quq15e7) and [backlight module](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.6c012e8dXCnkcR&id=527041765378&_u=g7t9quq96ad).

Because interface pinouts and drivers vary across displays, the current hardware and firmware only support this exact LCD model. Please source the matching screen when building.

**Lithium Battery:**

The [lithium battery](https://item.taobao.com/item.htm?spm=a1z09.2.0.0.31b92e8dlyA6oc&id=610395536270&_u=g7t9quq8c1c) used in this build is `8000 mAh`, measuring `100 mm × 60 mm × 9 mm` (L × W × T). Any alternative battery that fits these dimensions can be used.

**Enclosure:**

3D model files are located in the `3.Model` folder (top and bottom shells) and can be printed directly on a 3D printer.

**Fasteners:**

- Screws: `M3 × 5` (×4), `M3 × 9` (×4)
- Standoffs: `M3 × 12` (×4)

**Assembly Animation:**

![Assembly Animation](4.Images/%E7%BB%84%E8%A3%85.gif)

### Software & Design Tools

1. Firmware Development: Keil5
2. PCB Design: Altium Designer 2020
3. Enclosure CAD: Autodesk Fusion 360

### Usage Instructions

![Device Overview and Button Layout](4.Images/en/device_overview.jpg)

As labeled in the photo above, all displayed readouts and button functions are marked directly:

1. **Power / Output (`ON/OFF`)**: Long press to power the unit on or off; short press to enable or disable power output.
2. **SET & Left/Right (`<` / `>`) Buttons**: Use these buttons to adjust **Backlight Set** (`0–5`), **Voltage Set** (`0.7 V – 22 V`), and **Current Set** (`0 A – 2 A`).

### Contributors

1. Lyu Tong (吕桐)
