# Mini-TFT-Drawing-Board

A small project based on an ILI9341 touch display and the ESP32 Microcontroller

A simple touch controlled drawing board featuring color and thickness selection and an eraser to erase drawings. All features listed in the features section below.

![Hello World Image](./helloWorld.jpeg)

---

### Features Implemented:
- **Freehand Drawing:** Drawing using your own hand or using a stylus on the ILI9341 resistive touch display.
- **Color Selection:** Select drawing color and thickness from a given present of colors
- **Thickness Selection:** Select thickiness of the currently chosen color using the slider provided
- **Eraser Tool** to erase drawn stuff
- **Built in Touch calibration** for the ILI9341 display

---

### Bill of Materials

| PART | PURPOSE | QUANTITY | BUY LINK (India only) |
| ---- | ------- | -------- | --------------------- | 
| ESP32 | Main processing unit and for driving display | 1 | <a href="https://robu.in/product/esp32-38pin-development-board-wifibluetooth-ultra-low-power-consumption-dual-core/">robu.in buy link</a> |
| ILI9341 Touch Display | Main display on which everything will be shown and displayed | 1 | <a href="https://robu.in/product/ntl-28-inch-spi-touch-screen-module-tft-interface-240320-v12/">robu.in buy link</a> |

---

### Software Dependencies:

- <a href="https://github.com/Bodmer/TFT_espi">TFT_eSPI</a>
- <a href="https://github.com/Bodmer/TFT_eWidget">TFT_eWidget</a>

---

### Hardware Design:

#### Circuit Diagram:

> [!IMPORTANT]
> The TFT_eSPI library as a `User_Setup.h` file which must be modified to the correct pin definitions based on the used MCU board else display will remain blank all the time

| Pin Number on ESP32 | Pin on ILI9341 |
| ------------------- | -------------- |
| 3V3 | VCC, LED |
| GND | GND |
| 


| Pin on ESP32 | Pin on TFT ILI9341 Display |
| ---- | ----- |
| 3V3 | VCC |
| GND | GND |
| D2 | DC |
| D4 | RST |
| D15 | CS |
| D18 | SCK |
| D23 | MOSI, TOUCH_DIN |
| D19 | MISO, TOUCH_DOUT |
| D21 | TOUCH_CS |

