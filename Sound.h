#ifndef SOUND_H
#define SOUND_H

#define C4 262
#define D4 294
#define E4 330
#define F4 349
#define G4 392

int melody[] = {
  G4, E4, E4, F4, D4, D4, C4, E4, G4,
  // G4, E4, E4, F4, D4, D4, C4, E4, C4,
  // C4, E4, E4, F4, D4, D4, C4, E4, G4,
  // G4, E4, E4, F4, D4, D4, C4, E4, C4
};

int duration[] = {
  500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000,
  // 500, 500, 500, 500, 500, 500, 250, 250, 1000
};

#endif
