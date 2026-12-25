#include "buttons.h"

int btnX[NUM_BUTTONS];
int btnY = 0;

const int buttonW = 20, buttonH = 20;
const int popUpW = 100, popUpH = 75;
const int screenW = 320, screenH = 240;
bool states[] = {true, true, true, true};
uint16_t currentColor = TFT_GREEN;
char* current = "pen";
bool drawEnable = true;
int xp, yp, thickness = 3;

void setup(void) {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(3);
  tft.setSwapBytes(true);
  touch_calibrate();
  tft.fillScreen(TFT_WHITE);
  initButtons();
  initSlider();
}

void loop() {
  uint16_t x, y;
  bool pressed = tft.getTouch(&x, &y);
  bool toolBarTouch = false;

  if (pressed && !states[0]){
    for (int i = 0; i < COLOR_COUNT; i++){
      bool hit = colorButtons[i]->contains(x, y);
      colorButtons[i]->press(hit);

      if (hit && colorButtons[i]->justPressed()){
        currentColor = colorValues[i];
        current = "pen";
        thickness = 4;
        drawAction();
        break;
      }
    }
  }

  if (pressed && !states[0] && s1.checkTouch(x, y)){ thickness = s1.getSliderPosition(); toolBarTouch = true; }

  for (int i=0; i < NUM_BUTTONS; i++){
    bool hit = pressed && btn[i]->contains(x, y);
    btn[i]->press(hit);
    Serial.println(x, y);
    if (hit){
      toolBarTouch = true;
      if (btn[i]->justPressed()) btn[i]->pressAction();
    }
  }


  if (!pressed || toolBarTouch || !states[0]){
    xp=0, yp=0;
    drawEnable = states[0];
    return;
  }
  drawEnable = true;
  if (current != nullptr && strcmp(current, "pen") == 0) {
    if (xp == 0 && yp == 0) xp = x, yp = y;
    else tft.drawWideLine(xp, yp, x, y, thickness, currentColor);
    xp = x,yp = y;
  }
  else if (current != nullptr && strcmp(current, "eraser") == 0) {
    currentColor = TFT_WHITE;
    thickness = 5;
    current = "pen";
    xp = x, yp = y;
  }
}

///////////////////

void drawAction() {
 static uint16_t buffer[popUpW * popUpH];
  if (states[0]) {
    int centerX = btnX[0] + (buttonW / 2);
    tft.readRect(centerX - (popUpW / 2), btnY+buttonH +1, popUpW, popUpH, buffer);
    tft.fillRect(centerX - (popUpW / 2), btnY + buttonH + 1, popUpW, popUpH, TFT_YELLOW);
    int popupX = centerX - (popUpW / 2);
    int popupY = btnY + buttonH + 1;
    for (int i = 0; i < COLOR_COUNT; i++ ){
      colorButtons[i]->initButtonUL(popupX + 5 + (i % 4) * 22, popupY + 5 + (i / 4) * 22, buttonW, buttonH, TFT_BLACK, colorValues[i], TFT_BLACK, "", 0);
      colorButtons[i]->drawSmoothButton(false, 1, TFT_WHITE);
    }
    s1.drawSlider(80, 70, param);
    s1.setSliderPosition(4);
    tft.fillRect(80, 70, popUpW-10, 5, TFT_YELLOW);
    tft.fillRect(80, 85, popUpW-10, 5, TFT_YELLOW);
  } else {
    int centerX = btnX[0] + (buttonW / 2);
    tft.pushRect(centerX - (popUpW / 2), btnY + buttonH + 1, popUpW, popUpH, buffer);
  }
  states[0] = !states[0];
}
void eraseAction() {current = "eraser";}
void selectAction() {current = "cursor";}
void lineAction() {
  if (states[3]) {
    int centerX = btnX[3] + (buttonW / 2);
    tft.fillRect(centerX - (popUpW / 2), btnY + buttonH + 1, popUpW, popUpH, TFT_MAGENTA);
  } else {
    int centerX = btnX[3] + (buttonW / 2);
    tft.fillRect(centerX - (popUpW / 2), btnY + buttonH + 1, popUpW, popUpH, TFT_WHITE);
  }
  current = "line";
  states[3] = !states[3];
}
void (*actions[])() = {drawAction, eraseAction, selectAction, lineAction};
void initButtons() {
  int count = (icons_len < NUM_BUTTONS) ? icons_len : NUM_BUTTONS;
  int x = (screenW - ((buttonW + 2) * count)) / 2;
  btnY = 0;

  for (int i = 0; i < count; i++) {
    btnX[i] = x;
    btn[i]->initButtonUL(x, btnY, buttonW + 1, buttonH + 1,
                         TFT_BLACK, TFT_ORANGE, TFT_BLACK, "", 1);
    btn[i]->drawSmoothButton(false, 1, TFT_WHITE);
    tft.pushImage(x + 1, btnY, buttonW, buttonH, icons[i], 0x0000);
    btn[i]->setPressAction(actions[i]);
    x += buttonW + 2;
  }

  draw.setPressAction(drawAction);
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
void initSlider() {

  param.slotWidth = 9;
  param.slotLength = popUpW-10;
  param.slotColor = TFT_BLUE;
  param.slotBgColor = TFT_WHITE;
  param.orientation = H_SLIDER;

  // Slider control knob parameters (smooth rounded rectangle)
  param.knobWidth = 15; // along x
  param.knobHeight = 15; // along y 
  param.knobRadius = 15/2; // border raidus
  param.knobColor = TFT_WHITE;
  param.knobLineColor = TFT_RED;

  param.sliderLT = 1;
  param.sliderRB = 15;
  param.startPosition = 4;
  param.sliderDelay = 0;

}
