#include <cstdint>
#include <string>

#include "Characters.h"
#include "HardwareController.h"
#include "Shapes.h"
#include "Sound.h"

HardwareController::HardwareController()
  : matrix(HARDWARE_TYPE, MATRIX_CS_PIN, NUM_OF_MODULES),
    lcd(LCD_ADDRESS, 16, 2),
    isRunning(true) {
  initHardware();
}

void HardwareController::setup() {
  game.setEventListener(HardwareController::staticEventHandler, this);
}

void HardwareController::run() {
  while (isRunning) {
    switch (state) {
      case MENU:
        handleMenu();
        break;
      case PRE_GAME:
        handlePregame();
        break;
      case GAME:
        if (selectedGame == TETRIS)
          playTetris();
        break;
    }
  }
}

void HardwareController::staticEventHandler(void* context, TetrisEvent event, uint8_t data) {
  HardwareController* instance = static_cast<HardwareController*>(context);
  if (instance)
    instance->handleEvent(event, data);
}

void HardwareController::handleEvent(TetrisEvent event, uint8_t data) {
  switch (event) {
    case BOARD_UPDATED:
      render();
      break;
    case SCORE_UPDATED:
      lcd.setCursor(7, 0);
      lcd.print(game.getScore());
      lcd.setCursor(7, 1);
      lcd.print(game.getLevel());
      playTone(C4, 200);
      break;
    case GAME_OVER:
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print("GAME OVER!!!");
      lcd.setCursor(0, 1);
      lcd.print(String("Your score: ") + game.getScore());
      playTone(C4, 200);
      displayGameOver();
      break;
  }
}

void HardwareController::initHardware() {
  Serial.begin(115200);
  ledcAttach(BUZZER_PIN, 1000, 8);
  pinMode(BUTTON_1_PIN, INPUT_PULLDOWN);
  pinMode(BUTTON_2_PIN, INPUT_PULLDOWN);
  pinMode(JOYSTICK_SWITCH_PIN, INPUT_PULLDOWN);
  lcd.init();
  lcd.backlight();
  matrix.begin();
}

void HardwareController::updateInputs() {
  static unsigned long lastInputTime = 0;
  if (millis() - lastInputTime < 150)
    return;

  bool inputChanged = false;

  if (digitalRead(BUTTON_1_PIN) == HIGH) {
    inputChanged = true;
  }

  if (digitalRead(BUTTON_2_PIN) == HIGH) {
    inputChanged = true;
  }

  if (digitalRead(JOYSTICK_SWITCH_PIN) == HIGH) {
    inputChanged = true;
  }

  joystickY = analogRead(JOYSTICK_X_PIN);
  joystickX = analogRead(JOYSTICK_Y_PIN);

  fastUpdate = (joystickY > JOYSTICK_UPPER_THRESHOLD);

  if (joystickY < JOYSTICK_LOWER_THRESHOLD) {
    game.rotatePiece();
    inputChanged = true;
  }
  if (joystickX < JOYSTICK_LOWER_THRESHOLD) {
    game.moveRight();
    inputChanged = true;
  }
  if (joystickX > JOYSTICK_UPPER_THRESHOLD) {
    game.moveLeft();
    inputChanged = true;
  }

  if (inputChanged)
    lastInputTime = millis();
}

void HardwareController::render() {
  matrix.clear();
  drawBoard();
  drawPiece();
}

void HardwareController::lightPixel(uint8_t x, uint8_t y) {
  matrix.setPoint(COLS - 1 - x, y, 1);
}

void HardwareController::drawBoard() {
  for (int i = 0; i < COLS; i++)
    for (int j = 0; j < ROWS; j++)
      if (game.getCell(i, j))
        lightPixel(i, j);
}

void HardwareController::drawPiece() {
  for (int sx = 0; sx < 4; sx++) {
    for (int sy = 0; sy < 4; sy++) {

      if (game.getPieceValue(sx, sy) == 0)
        continue;

      int x = game.piece.x + sx;
      int y = game.piece.y + sy;

      // if (x < 0 || x >= ROWS || y < 0 || y >= COLS)
      //   continue;

      lightPixel(x, y);
    }
  }
}

void HardwareController::playTone(int frequency, int duration) {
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

void HardwareController::displayStaticImage(int moduleNo, const uint8_t bitmap[8]) {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      if (bitmap[y] & (1 << (7 - x))) {
        int physicalY = (moduleNo * 8) + y;
        lightPixel(x, physicalY);
      }
    }
  }
}

void HardwareController::displayGameOver() {
  matrix.clear();
  displayStaticImage(3, CHAR_G);
  displayStaticImage(2, CHAR_A);
  displayStaticImage(1, CHAR_M);
  displayStaticImage(0, CHAR_E);
  delay(1000);
  matrix.clear();
  displayStaticImage(3, CHAR_O);
  displayStaticImage(2, CHAR_V);
  displayStaticImage(1, CHAR_E);
  displayStaticImage(0, CHAR_R);
  delay(1000);
  matrix.clear();
}

int HardwareController::getGameSpeed() {
  if (game.getLevel() > 10)
    return 50;
  int speeds[] = { 0, 200, 175, 155, 135, 120, 105, 90, 80, 70, 60 };
  return speeds[game.getLevel()];
}

void HardwareController::updateScrollingText() {
  if (millis() - lastScrollTime > 300) {
    lcd.setCursor(0, 1);

    String displayPart = "";

    for (int i = 0; i < 16; i++) {
      int charIndex = (scrollPos + i) % longMessage.length();
      displayPart += longMessage[charIndex];
    }

    lcd.print(displayPart);

    scrollPos++;
    if (scrollPos >= longMessage.length()) {
      scrollPos = 0;
    }

    lastScrollTime = millis();
  }
}

void HardwareController::handleMenu() {
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Stack N Drop");
  lcd.setCursor(0, 1);
  longMessage = "  1. Tetris  2. Stacker  ";
  while (state == MENU) {
    updateScrollingText();
    if (digitalRead(BUTTON_1_PIN) == HIGH) {
      selectedGame = TETRIS;
      state = PRE_GAME;
      delay(200);
    }
    if (digitalRead(BUTTON_2_PIN) == HIGH) {
      selectedGame = STACKER;
      state = PRE_GAME;
      delay(200);
    }
    delay(10);
  }
}

void HardwareController::handlePregame() {
  lcd.clear();
  lcd.setCursor(5, 0);

  if (selectedGame == 1)
    lcd.print("Tetris");
  else
    lcd.print("Stacker");

  lcd.setCursor(0, 1);
  longMessage = "  1. Start  2. Back  Highest Score: XXX  ";
  while (state == PRE_GAME) {
    updateScrollingText();
    if (digitalRead(BUTTON_1_PIN) == HIGH) {
      state = GAME;
      delay(200);
    }
    if (digitalRead(BUTTON_2_PIN) == HIGH) {
      state = MENU;
      delay(200);
    }
    delay(10);
  }
}

void HardwareController::playTetris() {
  game.reset();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(String("Score: ") + game.getScore());
  lcd.setCursor(0, 1);
  lcd.print(String("Level: ") + game.getLevel());
  int lastTick = millis();
  while (game.isRunning) {
    int baseSpeed = getGameSpeed();
    int currentInterval = fastUpdate ? 20 : baseSpeed;

    if (millis() - lastTick > currentInterval) {
      game.tick();
      lastTick = millis();
    }
    updateInputs();
    delay(1);
  }
  state = PRE_GAME;
}
