#include "HardwareController.h"

void setup() {
  HardwareController* instance = new HardwareController();
  instance->setup();
  instance->run();
  delete instance;
}

void loop() {}
