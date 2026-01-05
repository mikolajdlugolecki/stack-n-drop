#include "Stacker.h"
#include <cstring>

Stacker::Stacker()
  : eventHandler(nullptr)
{
}

void Stacker::reset() {
  memset(board, 0, sizeof(board));
  currentRow = 0;
  currentWidth = 3;
  currentX = 0;
  direction = 1;
  isRunning = true;
  isWin = false;
  notify(Event::BOARD_UPDATED);
}

void Stacker::setEventListener(StackerEventHandler handler, void* context) {
  eventHandler = handler;
  eventContext = context;
}

void Stacker::notify(Event event, uint8_t data) {
  if (eventHandler != nullptr)
    eventHandler(eventContext, event, data);
}

void Stacker::tick() {
  if (!isRunning) return;

  currentX += direction;

  if (currentX < 0) {
    currentX = 1;
    direction = 1;
  } else if (currentX + currentWidth > BOARD_WIDTH) {
    currentX = BOARD_WIDTH - currentWidth - 1;
    direction = -1;
  }
  notify(Event::BOARD_UPDATED);
}

bool Stacker::confirm() {
  if (!isRunning) return false;

  checkOverlap();

  if (!isRunning) {
    notify(Event::GAME_OVER);
    return false;
  }

  currentRow++;

  direction = 1;
  currentX = 0;

  if (currentRow >= BOARD_HEIGHT) {
    isRunning = false;
    isWin = true;
    notify(Event::GAME_OVER);

  } else {
    notify(Event::SCORE_UPDATED);
  }

  return true;
}

void Stacker::checkOverlap() {
  for (int i = 0; i < currentWidth; i++) {
    board[currentRow][currentX + i] = 1;
  }

  if (currentRow == 0) return;

  int newWidth = 0;
  int newX = -1;

  for (int i = 0; i < currentWidth; i++) {
    int absoluteX = currentX + i;

    if (board[currentRow - 1][absoluteX] == 1) {
      if (newX == -1) newX = absoluteX;
      newWidth++;
    } else {
      board[currentRow][absoluteX] = 0;
    }
  }

  if (newWidth == 0) {
    isRunning = false;
  } else {
    currentWidth = newWidth;
  }
}

bool Stacker::getCell(uint8_t x, uint8_t y) {
  if (y < BOARD_HEIGHT && x < BOARD_WIDTH) {
    if (board[y][x]) return true;
  }

  if (isRunning && y == currentRow) {
    if (x >= currentX && x < currentX + currentWidth) return true;
  }

  return false;
}

uint32_t Stacker::getScore() {
  return currentRow;
}

uint8_t Stacker::getLevel() {
  return currentRow;
}

void Stacker::onEvent(StackerEventHandler handler) {
  eventHandler = handler;
}