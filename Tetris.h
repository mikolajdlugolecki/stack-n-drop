#ifndef TETRIS_H
#define TETRIS_H

#include <cstdint>
#include <random>

#include "Shapes.h"

struct Piece {
  int x;
  int y;
  Shape shape;
  Rotation rotation;
};

class Tetris {
public:
  Piece piece{};
  bool isRunning;

  Tetris();
  void tick();
  void moveLeft();
  void moveRight();
  void rotatePiece();
  void reset();
  bool getCell(uint8_t x, uint8_t y);
  uint8_t getPieceValue(uint8_t x, uint8_t y);
  uint32_t getScore();
  uint32_t getLevel();

  enum class Event {
    GAME_OVER,
    BOARD_UPDATED,
    PIECE_LOCKED,
    PIECE_SPAWNED,
    SCORE_UPDATED,
    ONE_LINE_CLEARED,
    TWO_LINES_CLEARED,
    THREE_LINES_CLEARED,
    FOUR_LINES_CLEARED
  };

  typedef void (*TetrisEventHandler)(void* context, Event event, uint8_t data);
  void onEvent(TetrisEventHandler handler);
  void setEventListener(TetrisEventHandler handler, void* context);

private:
  static const uint8_t boardWidth = 8;
  static const uint8_t boardHeight = 32;

  bool board[boardHeight][boardWidth]{};

  uint32_t score = 0;
  uint32_t level = 1;
  uint32_t linesCleared = 0;

  TetrisEventHandler eventHandler;

  void* eventContext;

  std::random_device dev;
  std::mt19937 rng;
  std::uniform_int_distribution<std::mt19937::result_type> randomPiece;
  std::uniform_int_distribution<std::mt19937::result_type> randomRotation;

  bool checkCollision(int testX, int testY);
  void clearBoard();
  void lockPiece();
  void notify(Event event, uint8_t data = 0);
  void spawnRandomPiece();
  int updateLines();
};

#endif
