#ifndef HARDWARECONTROLLER_H
#define HARDWARECONTROLLER_H

#include "config.h"
#include "Tetris.h"

class HardwareContoller {
  public:
    HardwareContoller();
    void setup();
    void run();

  private:
    MD_MAX72XX matrix;
    LiquidCrystal_I2C lcd;
    int joystickX;
    int joystickY;

    Tetris game;
    bool isRunning;

    static void staticEventHandler(void* context, TetrisEvent event, int data);
    void handleEvent(TetrisEvent event, int data);
    void initHardware();
    void updateInputs();
    void draw();
    void playTones(int frequencies[], int durations[]);
    void playTone(int frequency, int duration);
};

#endif
