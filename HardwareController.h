#ifndef HARDWARECONTROLLER_H
#define HARDWARECONTROLLER_H

#include <Preferences.h>
#include <cstdint>

#include "config.h"
#include "Tetris.h"

enum ControllerState {
  MENU = 0,
  PRE_GAME,
  GAME
};

enum Game {
  NO_GAME = 0,
  TETRIS,
  STACKER
};

class HardwareController {
public:
  HardwareController();
  void setup();
  void run();

private:
  MD_MAX72XX matrix;
  LiquidCrystal_I2C lcd;
  int joystickX;
  int joystickY;

  ControllerState state = MENU;
  Game selectedGame = NO_GAME;
  Preferences prefs;
  uint32_t highScore;

  Tetris game;
  bool isRunning;
  bool fastUpdate;
  unsigned long lastScrollTime = 0;
  int scrollPos = 0;
  String longMessage;

  static void staticEventHandler(void* context, TetrisEvent event, uint8_t data);
  void handleEvent(TetrisEvent event, uint8_t data);
  void initHardware();
  void updateInputs();
  void lightPixel(uint8_t x, uint8_t y);
  void render();
  void drawBoard();
  void drawPiece();
  void playTone(int frequency, int duration);
  void displayStaticImage(int moduleNo, const uint8_t bitmap[8]);
  void displayGameOver();
  int getGameSpeed();
  void updateScrollingText();
  void handleMenu();
  void handlePregame();
  void playTetris();
  bool newHighScore();
};

#endif
