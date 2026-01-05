#include <cstdint>
#include <string>

#include "Characters.h"
#include "HardwareController.h"
#include "Shapes.h"
#include "Sound.h"

HardwareController::HardwareController()
  : matrix(HARDWARE_TYPE, MATRIX_CS_PIN, NUM_OF_MODULES),
    lcd(LCD_ADDRESS, 16, 2),
    isRunning(true),
    state(State::MENU),
    game(Game::NO_GAME) {}

void HardwareController::setup() {
  initHardware();

  prefs.begin(PROJECT_NAME, false);
  highScore = prefs.getUInt("HighScore", 0);
  bestHeight = prefs.getUInt("BestHeight", 0);

  tetris.setEventListener(HardwareController::staticTetrisEventHandler, this);
  stacker.setEventListener(HardwareController::staticStackerEventHandler, this);
}

void HardwareController::run() {
  while (isRunning) {
    switch (state) {
      case State::MENU:
        handleMenu();
        break;
      case State::PRE_GAME:
        handlePregame();
        break;
      case State::GAME:
        if (game == Game::TETRIS)
          playTetrisGame();
        if (game == Game::STACKER)
          playStackerGame();
        break;
    }
    delay(1);
  }
}

void HardwareController::staticTetrisEventHandler(void* context, Tetris::Event event, uint8_t data) {
  HardwareController* instance = static_cast<HardwareController*>(context);
  if (instance)
    instance->handleTetrisEvent(event, data);
}

void HardwareController::staticStackerEventHandler(void* context, Stacker::Event event, uint8_t data) {
  HardwareController* instance = static_cast<HardwareController*>(context);
  if (instance)
    instance->handleStackerEvent(event, data);
}


void HardwareController::handleTetrisEvent(Tetris::Event event, uint8_t data) {
  switch (event) {
    case Tetris::Event::BOARD_UPDATED:
      renderTetrisBoard();
      break;
    case Tetris::Event::SCORE_UPDATED:
      updateTetrisScore();
      break;
    case Tetris::Event::PIECE_LOCKED:
      playSoundEffect(SoundEffect::PIECE_LOCKED);
      break;
    case Tetris::Event::PIECE_SPAWNED:
      playSoundEffect(SoundEffect::PIECE_SPAWNED);
      break;
    case Tetris::Event::ONE_LINE_CLEARED:
      playSoundEffect(SoundEffect::ONE_LINE_CLEARED);
      break;
    case Tetris::Event::TWO_LINES_CLEARED:
      playSoundEffect(SoundEffect::TWO_LINES_CLEARED);
      break;
    case Tetris::Event::THREE_LINES_CLEARED:
      playSoundEffect(SoundEffect::THREE_LINES_CLEARED);
      break;
    case Tetris::Event::FOUR_LINES_CLEARED:
      playSoundEffect(SoundEffect::FOUR_LINES_CLEARED);
      break;
    case Tetris::Event::GAME_OVER:
      endTetrisGame();
      break;
  }
}

void HardwareController::handleStackerEvent(Stacker::Event event, uint8_t data) {
  switch (event) {
    case Stacker::Event::BOARD_UPDATED:
      renderStackerBoard();
      break;
    case Stacker::Event::SCORE_UPDATED:
      updateStackerScore();
      break;
    case Stacker::Event::GAME_OVER:
      endStackerGame();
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

void HardwareController::updateTetrisInputs() {
  static unsigned long lastInputTime = 0;
  if (millis() - lastInputTime < 150)
    return;

  bool inputChanged = false;

  if (digitalRead(BUTTON_1_PIN) == HIGH) {
    tetris.reset();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Score: 0");
    lcd.setCursor(0, 1);
    lcd.print("Level: 1");
    renderTetrisBoard();

    playSoundEffect(SoundEffect::MENU_CHANGED);
    delay(300);
    return;
  }

  if (digitalRead(BUTTON_2_PIN) == HIGH) {
    tetris.isRunning = false;
    matrix.clear();
    playSoundEffect(SoundEffect::MENU_CHANGED);
    delay(300);
    return;
  }

  joystickY = analogRead(JOYSTICK_X_PIN);
  joystickX = analogRead(JOYSTICK_Y_PIN);

  fastUpdate = (joystickY > JOYSTICK_UPPER_THRESHOLD);

  if (joystickY < JOYSTICK_LOWER_THRESHOLD) {
    tetris.rotatePiece();
    playSoundEffect(SoundEffect::PIECE_ROTATED);
    inputChanged = true;
  }
  if (joystickX < JOYSTICK_LOWER_THRESHOLD) {
    tetris.moveRight();
    playSoundEffect(SoundEffect::PIECE_MOVED);

    inputChanged = true;
  }
  if (joystickX > JOYSTICK_UPPER_THRESHOLD) {
    tetris.moveLeft();
    playSoundEffect(SoundEffect::PIECE_MOVED);
    inputChanged = true;
  }

  if (inputChanged)
    lastInputTime = millis();
}

void HardwareController::lightPixel(uint8_t x, uint8_t y) {
  matrix.setPoint(COLS - 1 - x, y, 1);
}

void HardwareController::drawBoard() {
  for (int i = 0; i < COLS; i++)
    for (int j = 0; j < ROWS; j++)
      if (tetris.getCell(i, j))
        lightPixel(i, j);
}

void HardwareController::drawPiece() {
  for (int sx = 0; sx < 4; sx++) {
    for (int sy = 0; sy < 4; sy++) {

      if (tetris.getPieceValue(sx, sy) == 0)
        continue;

      int x = tetris.piece.x + sx;
      int y = tetris.piece.y + sy;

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
  for (int y = 0; y < 8; y++)
    for (int x = 0; x < 8; x++)
      if (bitmap[y] & (1 << (7 - x)))
        lightPixel(x, (moduleNo * 8) + y);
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

int HardwareController::getTetrisSpeed() {
  if (tetris.getLevel() > 10)
    return 50;
  int speeds[] = { 0, 200, 175, 155, 135, 120, 105, 90, 80, 70, 60 };
  return speeds[tetris.getLevel()];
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
    if (scrollPos >= longMessage.length())
      scrollPos = 0;

    lastScrollTime = millis();
  }
}

void HardwareController::handleMenu() {
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print(PROJECT_NAME);
  lcd.setCursor(0, 1);
  longMessage = "  1. Tetris  2. Stacker  ";
  while (state == State::MENU) {
    updateScrollingText();
    if (digitalRead(BUTTON_1_PIN) == HIGH) {
      game = Game::TETRIS;
      state = State::PRE_GAME;
      playSoundEffect(SoundEffect::MENU_CHANGED);
      delay(200);
    }
    if (digitalRead(BUTTON_2_PIN) == HIGH) {
      game = Game::STACKER;
      state = State::PRE_GAME;
      playSoundEffect(SoundEffect::MENU_CHANGED);
      delay(200);
    }
    delay(10);
  }
}

void HardwareController::handlePregame() {
  lcd.clear();
  lcd.setCursor(5, 0);

  if (game == Game::TETRIS) {
    lcd.print("Tetris");
    longMessage = String("  1. Start  2. Back  Highest score: ") + highScore + String("  ");
  } else if (game == Game::STACKER) {
    lcd.print("Stacker");
    longMessage = String("  1. Start  2. Back  Best height: ") + bestHeight + String("  ");
  }

  lcd.setCursor(0, 1);
  while (state == State::PRE_GAME) {
    updateScrollingText();
    if (digitalRead(BUTTON_1_PIN) == HIGH) {
      state = State::GAME;
      playSoundEffect(SoundEffect::MENU_CHANGED);
      delay(200);
    }
    if (digitalRead(BUTTON_2_PIN) == HIGH) {
      state = State::MENU;
      playSoundEffect(SoundEffect::MENU_CHANGED);
      delay(200);
    }
    delay(10);
  }
}

void HardwareController::playTetrisGame() {
  tetris.reset();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(String("Score: ") + tetris.getScore());
  lcd.setCursor(0, 1);
  lcd.print(String("Level: ") + tetris.getLevel());
  int lastTick = millis();
  while (tetris.isRunning) {
    int baseSpeed = getTetrisSpeed();
    int currentInterval = fastUpdate ? 20 : baseSpeed;

    if (millis() - lastTick > currentInterval) {
      if (currentInterval == 20)
        playTone(A4, 15);
      tetris.tick();
      lastTick = millis();
    }
    updateTetrisInputs();
    delay(1);
  }
  state = State::PRE_GAME;
}

void HardwareController::playStackerGame() {
  stacker.reset();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(String("Height: ") + stacker.getHeight());
  lcd.setCursor(0, 1);
  lcd.print(String("Speed: 150"));

  unsigned long lastTick = millis();
  bool buttonPressedBefore = false;

  while (stacker.isRunning) {
    int speed = 150 - (stacker.getHeight() * 3.5);
    if (speed < 20) speed = 20;

    if (millis() - lastTick > speed) {
      stacker.tick();
      lastTick = millis();
    }

    lcd.setCursor(0, 1);
    lcd.print(String("Speed: ") + speed);

    if (digitalRead(BUTTON_2_PIN) == HIGH) {
      stacker.isRunning = false;
      matrix.clear();
      playSoundEffect(SoundEffect::MENU_CHANGED);
      delay(300);
      state = State::PRE_GAME;
      return;
    }

    bool currentButtonState = (digitalRead(BUTTON_1_PIN) == HIGH);

    if (currentButtonState && !buttonPressedBefore) {
      stacker.confirm();
      playTone(C5, 50);
      delay(50);
    }
    buttonPressedBefore = currentButtonState;

    delay(1);
  }

  if (stacker.isWin) {
    lcd.clear();
    lcd.print("YOU WIN!");
  }
  state = State::PRE_GAME;
}

void HardwareController::playSoundEffect(SoundEffect soundEffect) {
  switch (soundEffect) {
    case SoundEffect::MENU_CHANGED:
      playTone(G4, 200);
      break;
    case SoundEffect::SCORE_UPDATED:
      playTone(C4, 200);
      break;
    case SoundEffect::PIECE_LOCKED:
      playTone(F4, 70);
      break;
    case SoundEffect::PIECE_SPAWNED:
      playTone(D5, 20);
      break;
    case SoundEffect::PIECE_ROTATED:
      playTone(E5, 35);
      break;
    case SoundEffect::PIECE_MOVED:
      playTone(C5, 25);
      break;
    case SoundEffect::ONE_LINE_CLEARED:
      playTone(C5, 50);
      playTone(E5, 80);
      break;
    case SoundEffect::TWO_LINES_CLEARED:
      playTone(C5, 40);
      playTone(E5, 40);
      playTone(G5, 120);
      break;
    case SoundEffect::THREE_LINES_CLEARED:
      playTone(C5, 40);
      playTone(E5, 40);
      playTone(G5, 40);
      playTone(C6, 160);
      break;
    case SoundEffect::FOUR_LINES_CLEARED:
      playTone(G4, 60);
      playTone(C5, 60);
      playTone(E5, 60);
      playTone(G5, 200);
      break;
    case SoundEffect::NEW_RECORD:
      playTone(E5, 100);
      playTone(G5, 100);
      playTone(C6, 300);
      break;
    case SoundEffect::GAME_OVER:
      playTone(C5, 150);
      playTone(A4, 150);
      playTone(F4, 150);
      playTone(C4, 300);
      break;
  }
}

void HardwareController::renderTetrisBoard() {
  matrix.clear();
  drawBoard();
  drawPiece();
}

void HardwareController::renderStackerBoard() {
  matrix.clear();
  for (int y = 0; y < ROWS; y++)
    for (int x = 0; x < COLS; x++)
      if (stacker.getCell(x, y))
        lightPixel(x, y);
}

void HardwareController::updateTetrisScore() {
  lcd.setCursor(7, 0);
  lcd.print(tetris.getScore());
  lcd.setCursor(7, 1);
  lcd.print(tetris.getLevel());
  playSoundEffect(SoundEffect::SCORE_UPDATED);
}

void HardwareController::endTetrisGame() {
  lcd.clear();
  lcd.setCursor(2, 0);
  uint32_t currentScore = tetris.getScore();
  if (currentScore > highScore) {
    highScore = currentScore;
    prefs.putUInt("HighScore", highScore);
    lcd.print("NEW RECORD!!");
    lcd.setCursor(0, 1);
    lcd.print("Your score: " + String(highScore));
    playSoundEffect(SoundEffect::NEW_RECORD);
    displayGameOver();
    delay(2000);
    return;
  }
  lcd.print("GAME OVER!!!");
  lcd.setCursor(0, 1);
  lcd.print(String("Your score: ") + tetris.getScore());
  playSoundEffect(SoundEffect::GAME_OVER);
  displayGameOver();
  delay(2000);
}

void HardwareController::endStackerGame() {
  lcd.clear();
  lcd.setCursor(2, 0);
  uint32_t currentHeight = stacker.getHeight();
  if (currentHeight > bestHeight) {
    bestHeight = currentHeight;
    prefs.putUInt("BestHeight", bestHeight);
    lcd.print("NEW RECORD!!");
    lcd.setCursor(0, 1);
    lcd.print("Your height: " + String(bestHeight));
    playSoundEffect(SoundEffect::NEW_RECORD);
    displayGameOver();
    delay(2000);
    return;
  }
  lcd.print("GAME OVER!!!");
  lcd.setCursor(0, 1);
  lcd.print(String("Your height: ") + stacker.getHeight());
  playSoundEffect(SoundEffect::GAME_OVER);
  displayGameOver();
  delay(2000);
}

void HardwareController::updateStackerScore() {
  lcd.setCursor(0, 0);
  lcd.print(String("Height: ") + stacker.getHeight());
}
