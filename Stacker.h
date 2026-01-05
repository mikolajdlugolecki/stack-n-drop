#ifndef STACKER_H
#define STACKER_H

#include <cstdint>


class Stacker {
public:
  bool isRunning;
  bool isWin;

  Stacker();
  void reset();
  void tick();
  bool confirm();
  bool getCell(uint8_t x, uint8_t y);
  uint32_t getScore();
  uint8_t getLevel();

  enum class Event {
    BOARD_UPDATED,
    SCORE_UPDATED,
    GAME_OVER
  };

  typedef void (*StackerEventHandler)(void* context, Event event, uint8_t data);
  void onEvent(StackerEventHandler handler);
  void setEventListener(StackerEventHandler handler, void* context);

private:
  static const int BOARD_WIDTH = 8;
  static const int BOARD_HEIGHT = 32;

  uint8_t board[BOARD_HEIGHT][BOARD_WIDTH];

  int currentRow;
  int currentX;
  int currentWidth;
  int direction;

  StackerEventHandler eventHandler;
  void* eventContext;

  void checkOverlap();
  void notify(Event event, uint8_t data = 0);
};

#endif