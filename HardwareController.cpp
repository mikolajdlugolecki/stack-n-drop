#include "HardwareController.h"

HardwareContoller::HardwareContoller() :
  matrix(HARDWARE_TYPE, MATRIX_CS_PIN, NUM_OF_MODULES),
  lcd(LCD_ADDRESS, 16, 2),
  isRunning(true) {
    initHardware();
}

void HardwareContoller::setup(){
  game.setEventListener(HardwareContoller::staticEventHandler, this);
}

void HardwareContoller::run(){
  unsigned long lastTick = 0;
  while(isRunning){
    unsigned long now = millis();
    if(now -  lastTick > 500){
      game.tick();
      lastTick = now;
    }
    updateInputs();
    delay(1);
  }
}

void HardwareContoller::staticEventHandler(void* context, TetrisEvent event, int data){
  HardwareContoller* instance = static_cast<HardwareContoller*>(context);
  if(instance)
    instance->handleEvent(event, data);
}

void HardwareContoller::handleEvent(TetrisEvent event, int data){
  switch(event){
    case BOARD_UPDATED:
      draw();
      break;
    case GAME_OVER:
      isRunning = false;
      break;
  }
}

void HardwareContoller::initHardware() {
  Serial.begin(115200);
  ledcAttach(BUZZER_PIN, 1000, 8);
  pinMode(BUTTON_1_PIN, INPUT_PULLDOWN);
  pinMode(BUTTON_2_PIN, INPUT_PULLDOWN);
  pinMode(JOYSTICK_SWITCH_PIN, INPUT_PULLDOWN);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(2, 0);
  lcd.print("Stack N Drop");
  matrix.begin();
}

void HardwareContoller::updateInputs() {
  if (digitalRead(BUTTON_1_PIN) == HIGH) {
    // playTones(melody, duration);
    delay(200);
  }

  if (digitalRead(BUTTON_2_PIN) == HIGH) {
    matrix.clear();
    for (uint8_t row = 0; row < ROW_SIZE; row++) {
      matrix.setRow(row, 0xff);
      delay(200);
      matrix.setRow(row, 0x00);
    }
    matrix.clear();
    draw();
  }

  if (digitalRead(JOYSTICK_SWITCH_PIN) == HIGH)
    Serial.println("Joystick switch pressed!");

  joystickY = analogRead(JOYSTICK_X_PIN);
  joystickX = analogRead(JOYSTICK_Y_PIN);
  if (joystickY < JOYSTICK_LOWER_THRESHOLD)
    game.moveDown();
  if (joystickY > JOYSTICK_UPPER_THRESHOLD)
    game.moveUp();
  if (joystickX < JOYSTICK_LOWER_THRESHOLD)
    game.moveLeft();
  if (joystickX > JOYSTICK_UPPER_THRESHOLD)
    game.moveRight();
}

void HardwareContoller::draw() {
  for(int i = 0; i < COLS; i++)
    for(int j = 0; j < ROWS; j++)
      matrix.setPoint(i, j, game.getCell(i, j));
}

void HardwareContoller::playTones(int frequencies[], int durations[]){
  for (int i = 0; i < 9; i++)
    playTone(frequencies[i], durations[i]);
}

void HardwareContoller::playTone(int frequency, int duration) {
  if (frequency == 0) {
    ledcWrite(BUZZER_PIN, 0);
    delay(duration);
    return;
  }
  ledcWriteTone(BUZZER_PIN, frequency);
  ledcWrite(BUZZER_PIN, 128);
  delay(duration);
  ledcWrite(BUZZER_PIN, 0);
  delay(20);
}
