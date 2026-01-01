#include "HardwareController.h"

void setup() {
  HardwareContoller* instance = new HardwareContoller();
  instance->setup();
  instance->run();
  delete instance;
}

void loop() {}
