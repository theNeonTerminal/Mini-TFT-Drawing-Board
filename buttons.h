#pragma once
#include <Arduino.h>
#include <memory>
#include <ratio>

#include "FS.h"
#include <SPIFFS.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <TFT_eWidget.h>
#include "icons.h"

TFT_eSPI tft = TFT_eSPI();
#define CALIBRATION_FILE "/TouchCalData3"
#define REPEAT_CAL false

ButtonWidget draw   = ButtonWidget(&tft);
ButtonWidget erase  = ButtonWidget(&tft);
ButtonWidget line   = ButtonWidget(&tft);
ButtonWidget cursor = ButtonWidget(&tft);
ButtonWidget* btn[] = {&draw, &erase, &line, &cursor};
constexpr int NUM_BUTTONS = sizeof(btn) / sizeof(btn[0]);

ButtonWidget red = ButtonWidget(&tft);
ButtonWidget green = ButtonWidget(&tft);
ButtonWidget yellow = ButtonWidget(&tft);
ButtonWidget magenta = ButtonWidget(&tft);
ButtonWidget orange = ButtonWidget(&tft);
ButtonWidget black = ButtonWidget(&tft);
ButtonWidget blue = ButtonWidget(&tft);
ButtonWidget cyan = ButtonWidget(&tft);
constexpr int COLOR_COUNT = 8;
ButtonWidget* colorButtons[COLOR_COUNT] = {&red, &orange, &yellow, &black, &blue, &green, &magenta, &cyan};
uint16_t colorValues[COLOR_COUNT] = {TFT_RED, TFT_ORANGE, TFT_YELLOW, TFT_BLACK, TFT_BLUE, TFT_GREEN, TFT_MAGENTA, TFT_CYAN};
TFT_eSprite knob = TFT_eSprite(&tft); // Sprite for the slide knob
SliderWidget s1 = SliderWidget(&tft, &knob);
slider_t param;
