// #include <TFT_eSPI.h> // Hardware-specific library
// #include <SPI.h>
// TFT_eSPI tft = TFT_eSPI();       // Invoke custom library
// #define TFT_GREY 0x5AEB
//
// #define LOOP_PERIOD 35 // Display updates every 35 ms
//
// float ltx = 0;    // Saved x coord of bottom of needle
// uint16_t osx = 120, osy = 120; // Saved x & y coords
// uint32_t updateTime = 0;       // time for next update
//
// int old_analog =  -999; // Value last displayed
// int old_digital = -999; // Value last displayed
//
// int value[6] = {0, 0, 0, 0, 0, 0};
// int old_value[6] = { -1, -1, -1, -1, -1, -1};
// int d = 0;
//
// void setup(void) {
//   tft.init();
//   tft.setRotation(2);
//   Serial.begin(57600); // For debug
//   tft.fillScreen(TFT_BLACK);
//
//   analogMeter(); // Draw analogue meter
//
//   // Draw 6 linear meters
//   byte d = 40;
//   plotLinear("A0", 0, 160);
//   plotLinear("A1", 1 * d, 160);
//   plotLinear("A2", 2 * d, 160);
//   plotLinear("A3", 3 * d, 160);
//   plotLinear("A4", 4 * d, 160);
//   plotLinear("A5", 5 * d, 160);
//
//   updateTime = millis(); // Next update time
// }
//
//
// void loop() {
//   if (updateTime <= millis()) {
//     updateTime = millis() + LOOP_PERIOD;
//
//     d += 4; if (d >= 360) d = 0;
//
//     //value[0] = map(analogRead(A0), 0, 1023, 0, 100); // Test with value form Analogue 0
//
//     // Create a Sine wave for testing
//     value[0] = 50 + 50 * sin((d + 0) * 0.0174532925);
//     value[1] = 50 + 50 * sin((d + 60) * 0.0174532925);
//     value[2] = 50 + 50 * sin((d + 120) * 0.0174532925);
//     value[3] = 50 + 50 * sin((d + 180) * 0.0174532925);
//     value[4] = 50 + 50 * sin((d + 240) * 0.0174532925);
//     value[5] = 50 + 50 * sin((d + 300) * 0.0174532925);
//
//     //unsigned long t = millis();
//
//     plotPointer();
//
//     plotNeedle(value[0], 0);
//
//     //Serial.println(millis()-t); // Print time taken for meter update
//   }
// }
//
//
// // #########################################################################
// //  Draw the analogue meter on the screen
// // #########################################################################
// void analogMeter()
// {
//   // Meter outline
//   tft.fillRect(0, 0, 239, 126, TFT_GREY);
//   tft.fillRect(5, 3, 230, 119, TFT_WHITE);
//
//   tft.setTextColor(TFT_BLACK);  // Text colour
//
//   // Draw ticks every 5 degrees from -50 to +50 degrees (100 deg. FSD swing)
//   for (int i = -50; i < 51; i += 5) {
//     // Long scale tick length
//     int tl = 15;
//
//     // Coordinates of tick to draw
//     float sx = cos((i - 90) * 0.0174532925);
//     float sy = sin((i - 90) * 0.0174532925);
//     uint16_t x0 = sx * (100 + tl) + 120;
//     uint16_t y0 = sy * (100 + tl) + 140;
//     uint16_t x1 = sx * 100 + 120;
//     uint16_t y1 = sy * 100 + 140;
//
//     // Coordinates of next tick for zone fill
//     float sx2 = cos((i + 5 - 90) * 0.0174532925);
//     float sy2 = sin((i + 5 - 90) * 0.0174532925);
//     int x2 = sx2 * (100 + tl) + 120;
//     int y2 = sy2 * (100 + tl) + 140;
//     int x3 = sx2 * 100 + 120;
//     int y3 = sy2 * 100 + 140;
//
//     // Yellow zone limits
//     //if (i >= -50 && i < 0) {
//     //  tft.fillTriangle(x0, y0, x1, y1, x2, y2, TFT_YELLOW);
//     //  tft.fillTriangle(x1, y1, x2, y2, x3, y3, TFT_YELLOW);
//     //}
//
//     // Green zone limits
//     if (i >= 0 && i < 25) {
//       tft.fillTriangle(x0, y0, x1, y1, x2, y2, TFT_GREEN);
//       tft.fillTriangle(x1, y1, x2, y2, x3, y3, TFT_GREEN);
//     }
//
//     // Orange zone limits
//     if (i >= 25 && i < 50) {
//       tft.fillTriangle(x0, y0, x1, y1, x2, y2, TFT_ORANGE);
//       tft.fillTriangle(x1, y1, x2, y2, x3, y3, TFT_ORANGE);
//     }
//
//     // Short scale tick length
//     if (i % 25 != 0) tl = 8;
//
//     // Recalculate coords incase tick lenght changed
//     x0 = sx * (100 + tl) + 120;
//     y0 = sy * (100 + tl) + 140;
//     x1 = sx * 100 + 120;
//     y1 = sy * 100 + 140;
//
//     // Draw tick
//     tft.drawLine(x0, y0, x1, y1, TFT_BLACK);
//
//     // Check if labels should be drawn, with position tweaks
//     if (i % 25 == 0) {
//       // Calculate label positions
//       x0 = sx * (100 + tl + 10) + 120;
//       y0 = sy * (100 + tl + 10) + 140;
//       switch (i / 25) {
//         case -2: tft.drawCentreString("0", x0, y0 - 12, 2); break;
//         case -1: tft.drawCentreString("25", x0, y0 - 9, 2); break;
//         case 0: tft.drawCentreString("50", x0, y0 - 6, 2); break;
//         case 1: tft.drawCentreString("75", x0, y0 - 9, 2); break;
//         case 2: tft.drawCentreString("100", x0, y0 - 12, 2); break;
//       }
//     }
//
//     // Now draw the arc of the scale
//     sx = cos((i + 5 - 90) * 0.0174532925);
//     sy = sin((i + 5 - 90) * 0.0174532925);
//     x0 = sx * 100 + 120;
//     y0 = sy * 100 + 140;
//     // Draw scale arc, don't draw the last part
//     if (i < 50) tft.drawLine(x0, y0, x1, y1, TFT_BLACK);
//   }
//
//   tft.drawString("%RH", 5 + 230 - 40, 119 - 20, 2); // Units at bottom right
//   tft.drawCentreString("%RH", 120, 70, 4); // Comment out to avoid font 4
//   tft.drawRect(5, 3, 230, 119, TFT_BLACK); // Draw bezel line
//
//   plotNeedle(0, 0); // Put meter needle at 0
// }
//
// // #########################################################################
// // Update needle position
// // This function is blocking while needle moves, time depends on ms_delay
// // 10ms minimises needle flicker if text is drawn within needle sweep area
// // Smaller values OK if text not in sweep area, zero for instant movement but
// // does not look realistic... (note: 100 increments for full scale deflection)
// // #########################################################################
// void plotNeedle(int value, byte ms_delay)
// {
//   tft.setTextColor(TFT_BLACK, TFT_WHITE);
//   char buf[8]; dtostrf(value, 4, 0, buf);
//   tft.drawRightString(buf, 40, 119 - 20, 2);
//
//   if (value < -10) value = -10; // Limit value to emulate needle end stops
//   if (value > 110) value = 110;
//
//   // Move the needle util new value reached
//   while (!(value == old_analog)) {
//     if (old_analog < value) old_analog++;
//     else old_analog--;
//
//     if (ms_delay == 0) old_analog = value; // Update immediately id delay is 0
//
//     float sdeg = map(old_analog, -10, 110, -150, -30); // Map value to angle
//     // Calculate tip of needle coords
//     float sx = cos(sdeg * 0.0174532925);
//     float sy = sin(sdeg * 0.0174532925);
//
//     // Calculate x delta of needle start (does not start at pivot point)
//     float tx = tan((sdeg + 90) * 0.0174532925);
//
//     // Erase old needle image
//     tft.drawLine(120 + 20 * ltx - 1, 140 - 20, osx - 1, osy, TFT_WHITE);
//     tft.drawLine(120 + 20 * ltx, 140 - 20, osx, osy, TFT_WHITE);
//     tft.drawLine(120 + 20 * ltx + 1, 140 - 20, osx + 1, osy, TFT_WHITE);
//
//     // Re-plot text under needle
//     tft.setTextColor(TFT_BLACK);
//     tft.drawCentreString("%RH", 120, 70, 4); // // Comment out to avoid font 4
//
//     // Store new needle end coords for next erase
//     ltx = tx;
//     osx = sx * 98 + 120;
//     osy = sy * 98 + 140;
//
//     // Draw the needle in the new postion, magenta makes needle a bit bolder
//     // draws 3 lines to thicken needle
//     tft.drawLine(120 + 20 * ltx - 1, 140 - 20, osx - 1, osy, TFT_RED);
//     tft.drawLine(120 + 20 * ltx, 140 - 20, osx, osy, TFT_MAGENTA);
//     tft.drawLine(120 + 20 * ltx + 1, 140 - 20, osx + 1, osy, TFT_RED);
//
//     // Slow needle down slightly as it approaches new postion
//     if (abs(old_analog - value) < 10) ms_delay += ms_delay / 5;
//
//     // Wait before next update
//     delay(ms_delay);
//   }
// }
//
// // #########################################################################
// //  Draw a linear meter on the screen
// // #########################################################################
// void plotLinear(char *label, int x, int y)
// {
//   int w = 36;
//   tft.drawRect(x, y, w, 155, TFT_GREY);
//   tft.fillRect(x + 2, y + 19, w - 3, 155 - 38, TFT_WHITE);
//   tft.setTextColor(TFT_CYAN, TFT_BLACK);
//   tft.drawCentreString(label, x + w / 2, y + 2, 2);
//
//   for (int i = 0; i < 110; i += 10)
//   {
//     tft.drawFastHLine(x + 20, y + 27 + i, 6, TFT_BLACK);
//   }
//
//   for (int i = 0; i < 110; i += 50)
//   {
//     tft.drawFastHLine(x + 20, y + 27 + i, 9, TFT_BLACK);
//   }
//
//   tft.fillTriangle(x + 3, y + 127, x + 3 + 16, y + 127, x + 3, y + 127 - 5, TFT_RED);
//   tft.fillTriangle(x + 3, y + 127, x + 3 + 16, y + 127, x + 3, y + 127 + 5, TFT_RED);
//
//   tft.drawCentreString("---", x + w / 2, y + 155 - 18, 2);
// }
//
// // #########################################################################
// //  Adjust 6 linear meter pointer positions
// // #########################################################################
// void plotPointer(void)
// {
//   int dy = 187;
//   byte pw = 16;
//
//   tft.setTextColor(TFT_GREEN, TFT_BLACK);
//
//   // Move the 6 pointers one pixel towards new value
//   for (int i = 0; i < 6; i++)
//   {
//     char buf[8]; dtostrf(value[i], 4, 0, buf);
//     tft.drawRightString(buf, i * 40 + 36 - 5, 187 - 27 + 155 - 18, 2);
//
//     int dx = 3 + 40 * i;
//     if (value[i] < 0) value[i] = 0; // Limit value to emulate needle end stops
//     if (value[i] > 100) value[i] = 100;
//
//     while (!(value[i] == old_value[i])) {
//       dy = 187 + 100 - old_value[i];
//       if (old_value[i] > value[i])
//       {
//         tft.drawLine(dx, dy - 5, dx + pw, dy, TFT_WHITE);
//         old_value[i]--;
//         tft.drawLine(dx, dy + 6, dx + pw, dy + 1, TFT_RED);
//       }
//       else
//       {
//         tft.drawLine(dx, dy + 5, dx + pw, dy, TFT_WHITE);
//         old_value[i]++;
//         tft.drawLine(dx, dy - 6, dx + pw, dy - 1, TFT_RED);
//       }
//     }
//   }
// }
//


// ////////////////////////////////////


// #include "FS.h"
//
// #include <SPI.h>
//
// #include <TFT_eSPI.h> // Hardware-specific library
//
// TFT_eSPI tft = TFT_eSPI();       // Invoke custom library
//
// // This is the file name used to store the touch coordinate
// // calibration data. Change the name to start a new calibration.
// #define CALIBRATION_FILE "/TouchCalData3"
//
// // Set REPEAT_CAL to true instead of false to run calibration
// // again, otherwise it will only be done once.
// // Repeat calibration if you change the screen rotation.
// #define REPEAT_CAL false
//
// bool SwitchOn = false;
//
// // Comment out to stop drawing black spots
// #define BLACK_SPOT
//
// // Switch position and size
// #define FRAME_X 100
// #define FRAME_Y 64
// #define FRAME_W 120
// #define FRAME_H 50
//
// // Red zone size
// #define REDBUTTON_X FRAME_X
// #define REDBUTTON_Y FRAME_Y
// #define REDBUTTON_W (FRAME_W/2)
// #define REDBUTTON_H FRAME_H
//
// // Green zone size
// #define GREENBUTTON_X (REDBUTTON_X + REDBUTTON_W)
// #define GREENBUTTON_Y FRAME_Y
// #define GREENBUTTON_W (FRAME_W/2)
// #define GREENBUTTON_H FRAME_H
//
// //------------------------------------------------------------------------------------------
// //------------------------------------------------------------------------------------------
// void setup(void)
// {
//   Serial.begin(115200);
//   tft.init();
//
//   // Set the rotation before we calibrate
//   tft.setRotation(3);
//
//   // call screen calibration
//   touch_calibrate();
//
//   // clear screen
//   tft.fillScreen(TFT_BLUE);
//
//   // Draw button (this example does not use library Button class)
//   redBtn();
// }
// //------------------------------------------------------------------------------------------
// //------------------------------------------------------------------------------------------
// void loop()
// {
//   uint16_t x, y;
//
//   // See if there's any touch data for us
//   if (tft.getTouch(&x, &y))
//   {
//     // Draw a block spot to show where touch was calculated to be
//     #ifdef BLACK_SPOT
//       tft.fillCircle(x, y, 2, TFT_BLACK);
//     #endif
//
//     if (SwitchOn)
//     {
//       if ((x > REDBUTTON_X) && (x < (REDBUTTON_X + REDBUTTON_W))) {
//         if ((y > REDBUTTON_Y) && (y <= (REDBUTTON_Y + REDBUTTON_H))) {
//           Serial.println("Red btn hit");
//           redBtn();
//         }
//       }
//     }
//     else //Record is off (SwitchOn == false)
//     {
//       if ((x > GREENBUTTON_X) && (x < (GREENBUTTON_X + GREENBUTTON_W))) {
//         if ((y > GREENBUTTON_Y) && (y <= (GREENBUTTON_Y + GREENBUTTON_H))) {
//           Serial.println("Green btn hit");
//           greenBtn();
//         }
//       }
//     }
//
//     Serial.println(SwitchOn);
//
//   }
// }
// //------------------------------------------------------------------------------------------
//
// void touch_calibrate()
// {
//   uint16_t calData[5];
//   uint8_t calDataOK = 0;
//
//   // check file system exists
//   if (!SPIFFS.begin()) {
//     Serial.println("Formatting file system");
//     SPIFFS.format();
//     SPIFFS.begin();
//   }
//
//   // check if calibration file exists and size is correct
//   if (SPIFFS.exists(CALIBRATION_FILE)) {
//     if (REPEAT_CAL)
//     {
//       // Delete if we want to re-calibrate
//       SPIFFS.remove(CALIBRATION_FILE);
//     }
//     else
//     {
//       File f = SPIFFS.open(CALIBRATION_FILE, "r");
//       if (f) {
//         if (f.readBytes((char *)calData, 14) == 14)
//           calDataOK = 1;
//         f.close();
//       }
//     }
//   }
//
//   if (calDataOK && !REPEAT_CAL) {
//     // calibration data valid
//     tft.setTouch(calData);
//   } else {
//     // data not valid so recalibrate
//     tft.fillScreen(TFT_BLACK);
//     tft.setCursor(20, 0);
//     tft.setTextFont(2);
//     tft.setTextSize(1);
//     tft.setTextColor(TFT_WHITE, TFT_BLACK);
//
//     tft.println("Touch corners as indicated");
//
//     tft.setTextFont(1);
//     tft.println();
//
//     if (REPEAT_CAL) {
//       tft.setTextColor(TFT_RED, TFT_BLACK);
//       tft.println("Set REPEAT_CAL to false to stop this running again!");
//     }
//
//     tft.calibrateTouch(calData, TFT_MAGENTA, TFT_BLACK, 15);
//
//     tft.setTextColor(TFT_GREEN, TFT_BLACK);
//     tft.println("Calibration complete!");
//
//     // store data
//     File f = SPIFFS.open(CALIBRATION_FILE, "w");
//     if (f) {
//       f.write((const unsigned char *)calData, 14);
//       f.close();
//     }
//   }
// }
//
// void drawFrame()
// {
//   tft.drawRect(FRAME_X, FRAME_Y, FRAME_W, FRAME_H, TFT_BLACK);
// }
//
// // Draw a red button
// void redBtn()
// {
//   tft.fillRect(REDBUTTON_X, REDBUTTON_Y, REDBUTTON_W, REDBUTTON_H, TFT_RED);
//   tft.fillRect(GREENBUTTON_X, GREENBUTTON_Y, GREENBUTTON_W, GREENBUTTON_H, TFT_DARKGREY);
//   drawFrame();
//   tft.setTextColor(TFT_WHITE);
//   tft.setTextSize(2);
//   tft.setTextDatum(MC_DATUM);
//   tft.drawString("ON", GREENBUTTON_X + (GREENBUTTON_W / 2), GREENBUTTON_Y + (GREENBUTTON_H / 2));
//   SwitchOn = false;
// }
//
// // Draw a green button
// void greenBtn()
// {
//   tft.fillRect(GREENBUTTON_X, GREENBUTTON_Y, GREENBUTTON_W, GREENBUTTON_H, TFT_GREEN);
//   tft.fillRect(REDBUTTON_X, REDBUTTON_Y, REDBUTTON_W, REDBUTTON_H, TFT_DARKGREY);
//   drawFrame();
//   tft.setTextColor(TFT_WHITE);
//   tft.setTextSize(2);
//   tft.setTextDatum(MC_DATUM);
//   tft.drawString("OFF", REDBUTTON_X + (REDBUTTON_W / 2) + 1, REDBUTTON_Y + (REDBUTTON_H / 2));
//   SwitchOn = true;
// }
//


//////////////////////////////////////////


#include "FS.h"
#include <SPI.h>
#include <TFT_eSPI.h>
#include <TFT_eWidget.h>
#include "icons.h"

TFT_eSPI tft = TFT_eSPI();
#define CALIBRATION_FILE "/TouchCalData3" // File where touch calibration is store
#define REPEAT_CAL false // make it true if you want to get touch calibration again and again

// buttons
ButtonWidget draw = ButtonWidget(&tft);
ButtonWidget erase = ButtonWidget(&tft);
ButtonWidget line = ButtonWidget(&tft);
const int buttonW = 20, buttonH = 20;

void setup(void){
  Serial.begin(115200);
  tft.init();
  tft.setRotation(3);
  tft.setSwapBytes(true);
  touch_calibrate();
  tft.fillScreen(TFT_WHITE);
  initButtons();
}
void loop(){
  uint16_t x, y;
  if (tft.getTouch(&x, &y)){
    
  }
}

void touch_calibrate(){
  uint16_t calData[5];
  uint8_t calDataOK = 0;

  // check file system exists
  if (!SPIFFS.begin()) {
    Serial.println("Formatting file system");
    SPIFFS.format();
    SPIFFS.begin();
  }

  // check if calibration file exists and size is correct
  if (SPIFFS.exists(CALIBRATION_FILE)) {
    if (REPEAT_CAL)
    {
      // Delete if we want to re-calibrate
      SPIFFS.remove(CALIBRATION_FILE);
    }
    else
    {
      File f = SPIFFS.open(CALIBRATION_FILE, "r");
      if (f) {
        if (f.readBytes((char *)calData, 14) == 14)
          calDataOK = 1;
        f.close();
      }
    }
  }

  if (calDataOK && !REPEAT_CAL) {
    // calibration data valid
    tft.setTouch(calData);
  } else {
    // data not valid so recalibrate
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(20, 0);
    tft.setTextFont(2);
    tft.setTextSize(1);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);

    tft.println("Touch corners as indicated");

    tft.setTextFont(1);
    tft.println();

    if (REPEAT_CAL) {
      tft.setTextColor(TFT_RED, TFT_BLACK);
      tft.println("Set REPEAT_CAL to false to stop this running again!");
    }

    tft.calibrateTouch(calData, TFT_MAGENTA, TFT_BLACK, 15);

    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.println("Calibration complete!");

    // store data
    File f = SPIFFS.open(CALIBRATION_FILE, "w");
    if (f) {
      f.write((const unsigned char *)calData, 14);
      f.close();
    }
  }
}
void initButtons(){
  draw.initButtonUL(0, 0, buttonW, buttonH, TFT_ORANGE, TFT_ORANGE, TFT_ORANGE, "", 1);
  draw.drawSmoothButton(false, 1, TFT_WHITE);
  tft.pushImage(0, 0, buttonW, buttonH, pen, 0x0000);

  draw.initButtonUL(20, 0, buttonW, buttonH, TFT_BLACK, TFT_RED, TFT_ORANGE, "", 1);
  draw.drawSmoothButton(false, 0, TFT_WHITE);
  tft.pushImage(20, 0, buttonW, buttonH, eraser, 0x0000);

  draw.initButtonUL(40, 0, buttonW, buttonH, TFT_BLACK, TFT_YELLOW, TFT_ORANGE, "", 1);
  draw.drawSmoothButton(false, 0, TFT_WHITE);
  tft.pushImage(40, 0, buttonW, buttonH, arrow, 0x0000);

  draw.initButtonUL(60, 0, buttonW, buttonH, TFT_BLACK, TFT_MAGENTA, TFT_ORANGE, "", 1);
  draw.drawSmoothButton(false, 0, TFT_WHITE);
  tft.pushImage(60, 0, buttonW, buttonH, square, 0x0000);
  btnL.setPressAction(drawAction);
  // btnL.setReleaseAction(btnL_releaseAction);
}
void drawAction(){

}
