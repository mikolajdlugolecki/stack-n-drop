#include "config.h"

MD_MAX72XX matrix = MD_MAX72XX(HARDWARE_TYPE, MATRIX_CS_PIN, NUM_OF_MODULES);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int melody[] = {
  G4, E4, E4, F4, D4, D4, C4, E4, G4,
  // G4, E4, E4, F4, D4, D4, C4, E4, C4,
  // C4, E4, E4, F4, D4, D4, C4, E4, G4,
  // G4, E4, E4, F4, D4, D4, C4, E4, C4
};

int duration[] = {
  500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000
};

int positionX = 7;
int positionY = 0;

bool changed = false;

int xValue = 0;
int yValue = 0;

void playTone(int frequency, int duration) {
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

void moveUp(){

}

void moveDown(){

}

void moveLeft(){

}

void moveRight(){

}

void setup() {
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
  matrix.setPoint(positionX, positionY, true);
}

void loop() {
  changed = false;
  if (digitalRead(BUTTON_1_PIN) == HIGH) {
    for (int i = 0; i < 9; i++)
      playTone(melody[i], duration[i]);
    delay(200);
  }
  if (digitalRead(BUTTON_2_PIN) == HIGH) {
    matrix.clear();
    matrix.setPoint(0, 0, true);
    for (uint8_t row = 0; row < ROW_SIZE; row++) {
      matrix.setRow(row, 0xff);
      delay(200);
      matrix.setRow(row, 0x00);
    }
    matrix.clear();
    matrix.setPoint(positionX, positionY, true);
  }
  if (digitalRead(JOYSTICK_SWITCH_PIN) == HIGH){
    Serial.println("Joystick switch pressed!");
  }
  // SWAPPED !!!
  yValue = analogRead(JOYSTICK_X_PIN);
  xValue = analogRead(JOYSTICK_Y_PIN);
  if (yValue < JOYSTICK_LOWER_THRESHOLD) {
    positionY = min(ROWS - 1, ++positionY);
    changed = true;
  }
  if (yValue > JOYSTICK_UPPER_THRESHOLD) {
    positionY = max(0, --positionY);
    changed = true;
  }
  if (xValue < JOYSTICK_LOWER_THRESHOLD) {
    positionX = max(0, --positionX);
    changed = true;
  }
  if (xValue > JOYSTICK_UPPER_THRESHOLD) {
    positionX = min(COLS - 1, ++positionX);
    changed = true;
  }
  if (changed) {
    matrix.clear();
    matrix.setPoint(positionX, positionY, true);
  }
  delay(100);
}
