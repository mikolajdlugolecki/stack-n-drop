#ifndef SHAPES_H
#define SHAPES_H

enum Shape {
  I_PIECE = 0,
  J_PIECE,
  L_PIECE,
  O_PIECE,
  S_PIECE,
  T_PIECE,
  Z_PIECE,
  NUM_OF_PIECES
};

enum Rotation {
  ZERO = 0,
  NINE_ZERO,
  ONE_EIGHT,
  TWO_SEVEN,
  NUM_OF_ROTATIONS
};

const uint8_t SHAPES[7][4][4] = {
  // I-Piece
  {
    { 0, 0, 0, 0 },
    { 1, 1, 1, 1 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // J-Piece
  {
    { 1, 0, 0, 0 },
    { 1, 1, 1, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // L-Piece
  {
    { 0, 0, 1, 0 },
    { 1, 1, 1, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // O-Piece
  {
    { 0, 1, 1, 0 },
    { 0, 1, 1, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // S-Piece
  {
    { 0, 1, 1, 0 },
    { 1, 1, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // T-Piece
  {
    { 0, 1, 0, 0 },
    { 1, 1, 1, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } },

  // Z-Piece
  {
    { 1, 1, 0, 0 },
    { 0, 1, 1, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 } }

};

#endif
