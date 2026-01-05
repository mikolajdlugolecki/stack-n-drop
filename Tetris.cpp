#include "Tetris.h"

#include <cmath>
#include <cstdint>
#include <cstring>

Tetris::Tetris()
  : score(0),
    isRunning(true),
    eventHandler(nullptr),
    rng(dev()),
    randomPiece(0, NUM_OF_PIECES - 1),
    randomRotation(0, NUM_OF_ROTATIONS - 1) {
  spawnRandomPiece();
}

void Tetris::tick() {
  if (!isRunning)
    return;

  int cleared;
  if (!checkCollision(piece.x, piece.y - 1))
    piece.y--;
  else {
    lockPiece();
    cleared = updateLines();
    if (cleared > 0) {
      switch (cleared) {
        case 1:
          notify(Event::ONE_LINE_CLEARED);
          break;
        case 2:
          notify(Event::TWO_LINES_CLEARED);
          break;
        case 3:
          notify(Event::THREE_LINES_CLEARED);
          break;
        case 4:
          notify(Event::FOUR_LINES_CLEARED);
          break;
      }
    } else {
      notify(Event::PIECE_LOCKED);
    }
    spawnRandomPiece();

    if (checkCollision(piece.x, piece.y)) {
      isRunning = false;
      notify(Event::GAME_OVER);
      return;
    }
    notify(Event::BOARD_UPDATED);
  }

  notify(Event::BOARD_UPDATED);
}

void Tetris::moveLeft() {
  if (!checkCollision(piece.x - 1, piece.y)) {
    piece.x--;
    notify(Event::BOARD_UPDATED);
  }
}

void Tetris::moveRight() {
  if (!checkCollision(piece.x + 1, piece.y)) {
    piece.x++;
    notify(Event::BOARD_UPDATED);
  }
}

void Tetris::onEvent(TetrisEventHandler handler) {
  eventHandler = handler;
}

bool Tetris::getCell(uint8_t x, uint8_t y) {
  if (x >= 0 && x < boardWidth && y >= 0 && y < boardHeight)
    return board[y][x];

  return 0;
}

void Tetris::notify(Event event, uint8_t data) {
  if (eventHandler != nullptr)
    eventHandler(eventContext, event, data);
}

void Tetris::setEventListener(TetrisEventHandler handler, void* context) {
  eventHandler = handler;
  eventContext = context;
}

void Tetris::clearBoard() {
  memset(board, 0, sizeof(board));
}

uint8_t Tetris::getPieceValue(uint8_t x, uint8_t y) {
  switch (piece.rotation) {
    case ZERO:
      return SHAPES[piece.shape][y][x];
      break;
    case NINE_ZERO:
      return SHAPES[piece.shape][3 - x][y];
      break;
    case ONE_EIGHT:
      return SHAPES[piece.shape][3 - y][3 - x];
      break;
    case TWO_SEVEN:
      return SHAPES[piece.shape][x][3 - y];
      break;
  }
  return 0;
}

bool Tetris::checkCollision(int testX, int testY) {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (getPieceValue(x, y) == 0)
        continue;

      int boardX = testX + x;
      int boardY = testY + y;

      if (boardX < 0 || boardX >= boardWidth || boardY < 0)
        return true;

      if (boardY < boardHeight)
        if (board[boardY][boardX] != 0)
          return true;
    }
  }
  return false;
}

void Tetris::lockPiece() {
  for (int y = 0; y < 4; y++) {
    for (int x = 0; x < 4; x++) {
      if (getPieceValue(x, y) == 0)
        continue;

      int boardX = piece.x + x;
      int boardY = piece.y + y;

      if (boardX >= 0 && boardX < boardWidth && boardY >= 0 && boardY < boardHeight)
        board[boardY][boardX] = 1;
    }
  }
  notify(Event::BOARD_UPDATED);
}

void Tetris::rotatePiece() {
  Rotation previousRotation = piece.rotation;
  piece.rotation = static_cast<Rotation>((static_cast<int>(piece.rotation) + 1) % NUM_OF_ROTATIONS);

  if (checkCollision(piece.x, piece.y))
    piece.rotation = previousRotation;
  else
    notify(Event::BOARD_UPDATED);
}

int Tetris::updateLines() {
  uint32_t linesInThisTick = 0;
  for (int y = 0; y < boardHeight; y++) {
    bool isFull = true;
    for (int x = 0; x < boardWidth; x++) {
      if (board[y][x] == 0) {
        isFull = false;
        break;
      }
    }

    if (isFull) {
      for (int ty = y; ty < boardHeight - 1; ty++)
        for (int tx = 0; tx < boardWidth; tx++)
          board[ty][tx] = board[ty + 1][tx];

      for (int tx = 0; tx < boardWidth; tx++)
        board[boardHeight - 1][tx] = 0;

      y--;
      linesInThisTick++;
      linesCleared++;
      if (linesInThisTick > 0) {
        uint32_t points[] = { 0, 100, 300, 500, 800 };
        score += points[linesInThisTick];
        level = (linesCleared / 3) + 1;
      }
      notify(Event::SCORE_UPDATED);
    }
  }
  return linesInThisTick;
}

void Tetris::spawnRandomPiece() {
  piece.x = boardWidth / 2 - 2;
  piece.y = boardHeight - 4;
  piece.shape = static_cast<Shape>(randomPiece(rng));
  piece.rotation = static_cast<Rotation>(randomRotation(rng));
  notify(Event::BOARD_UPDATED);
  notify(Event::PIECE_SPAWNED);
}

uint32_t Tetris::getScore() {
  return score;
}

uint32_t Tetris::getLevel() {
  return level;
}

void Tetris::reset() {
  clearBoard();
  score = 0;
  level = 1;
  linesCleared = 0;
  isRunning = true;
  spawnRandomPiece();
}
