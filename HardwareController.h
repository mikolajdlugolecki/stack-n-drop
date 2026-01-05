#ifndef HARDWARECONTROLLER_H
#define HARDWARECONTROLLER_H

#include <cstdint>
#include <Preferences.h>

#include "config.h"
#include "Tetris.h"
#include "Stacker.h"

class HardwareController {
public:
  HardwareController();
  void setup();
  void run();

private:
  MD_MAX72XX matrix;
  LiquidCrystal_I2C lcd;
  uint16_t joystickX;
  uint16_t joystickY;

  Preferences prefs;

  bool isRunning;
  unsigned long lastScrollTime = 0;
  int scrollPos = 0;
  String longMessage;

  enum class State {
    MENU = 0,
    PRE_GAME,
    GAME
  };

  enum class Game {
    NO_GAME = 0,
    TETRIS,
    STACKER
  };

  State state;
  Game game;

  /*
    GENERAL
  */
  enum class SoundEffect {
    MENU_CHANGED,
    SCORE_UPDATED,
    PIECE_LOCKED,
    PIECE_SPAWNED,
    PIECE_ROTATED,
    PIECE_MOVED,
    ONE_LINE_CLEARED,
    TWO_LINES_CLEARED,
    THREE_LINES_CLEARED,
    FOUR_LINES_CLEARED,
    NEW_RECORD,
    GAME_OVER
  };

  void initHardware();
  void lightPixel(uint8_t x, uint8_t y);
  void playSoundEffect(SoundEffect soundEffect);
  void playTone(int frequency, int duration);
  void displayStaticImage(int moduleNo, const uint8_t bitmap[8]);
  void displayGameOver();
  void updateScrollingText();
  void handleMenu();
  void handlePregame();

  /*
    TETRIS
  */
  Tetris tetris;
  bool fastUpdate;
  uint32_t highScore;
  static void staticTetrisEventHandler(void* context, Tetris::Event event, uint8_t data);
  void renderTetrisBoard();
  void updateTetrisInputs();
  void handleTetrisEvent(Tetris::Event event, uint8_t data);
  void drawBoard();
  void drawPiece();
  void updateTetrisScore();
  int getTetrisSpeed();
  void playTetrisGame();
  void endTetrisGame();

  /*
    STACKER
  */
  Stacker stacker;
  uint32_t bestHeight;
  static void staticStackerEventHandler(void* context, Stacker::Event event, uint8_t data);
  void renderStackerBoard();
  void updateStackerScore();
  void handleStackerEvent(Stacker::Event event, uint8_t data);
  void playStackerGame();
  void endStackerGame();
};

#endif
