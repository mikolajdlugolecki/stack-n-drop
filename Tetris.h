#ifndef TETRIS_H
#define TETRIS_H

#include <cstdint>
#include <random>

#include "Shapes.h"

enum TetrisEvent {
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

struct Piece {
  int x;
  int y;
  Shape shape;
  Rotation rotation;
};

typedef void (*TetrisEventHandler)(void* context, TetrisEvent event, uint8_t data);

class Tetris {
public:
  Piece piece{};
  bool isRunning;

  Tetris();
  void onEvent(TetrisEventHandler handler);
  void tick();
  void moveLeft();
  void moveRight();
  void rotatePiece();
  bool getCell(uint8_t x, uint8_t y);
  uint8_t getPieceValue(uint8_t x, uint8_t y);

  void setEventListener(TetrisEventHandler handler, void* context);
  uint32_t getScore();
  uint32_t getLevel();
  void reset();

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

  void notify(TetrisEvent event, uint8_t data = 0);
  void clearBoard();
  bool checkCollision(int testX, int testY);
  void lockPiece();
  int updateLines();
  void spawnRandomPiece();
};

#endif
