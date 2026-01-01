#include "Tetris.h"

#include <cmath>

Tetris::Tetris() :
  score(0),
  isRunning(true),
  eventHandler(nullptr) {

}

void Tetris::tick() {
  if(!isRunning) return;
}

void Tetris::moveDown(){
  board[positionX][positionY] = 0;
  positionY = std::min(boardHeight - 1, ++positionY);
  board[positionX][positionY] = 1;
  notify(BOARD_UPDATED);
}

void Tetris::moveUp(){
  board[positionX][positionY] = 0;
  positionY = std::max(0, --positionY);
  board[positionX][positionY] = 1;
  notify(BOARD_UPDATED);
}

void Tetris::moveLeft(){
  board[positionX][positionY] = 0;
  positionX = std::max(0, --positionX);
  board[positionX][positionY] = 1;
  notify(BOARD_UPDATED);
}

void Tetris::moveRight(){
  board[positionX][positionY] = 0;
  positionX = std::min(boardWidth - 1, ++positionX);
  board[positionX][positionY] = 1;
  notify(BOARD_UPDATED);
}

void Tetris::onEvent(TetrisEventHandler handler) {
  eventHandler = handler;
}

bool Tetris::getCell(int x, int y) {
  if(x >= 0 && x < boardWidth && y >= 0 && y < boardHeight)
    return board[x][y];
  return 0;
}

void Tetris::notify(TetrisEvent event, int data) {
  if(eventHandler != nullptr)
    eventHandler(eventContext, event, data);
}

void Tetris::setEventListener(TetrisEventHandler handler, void* context) {
  eventHandler = handler;
  eventContext = context;
}
