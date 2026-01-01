#ifndef TETRIS_H
#define TETRIS_H

enum TetrisEvent {
  GAME_OVER,
  BOARD_UPDATED,
  PIECE_LOCKED,
  LINE_CLEARED
};

typedef void (*TetrisEventHandler)(void* context, TetrisEvent event, int data);

class Tetris {
  public:
    Tetris();
    void onEvent(TetrisEventHandler handler);
    void tick();
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
    void rotate();
    bool getCell(int x, int y);
    void setEventListener(TetrisEventHandler handler, void* context);

  private:
    static const int boardWidth = 8;
    static const int boardHeight = 32;

    int positionX = 7;
    int positionY = 0;

    bool board[boardWidth][boardHeight]{};
    int score;
    bool isRunning;

    TetrisEventHandler eventHandler;
    void* eventContext;

    void notify(TetrisEvent event, int data = 0);
};

#endif
