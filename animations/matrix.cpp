#include "matrix.h"

CRGB leds[NUM_LEDS];

static int unzigzag(int x, int y)
{
  return y * WIDTH + (y % 2 == 0 ? x : WIDTH - 1 - x);
}

void setPixel(int x, int y, CRGB color)
{
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
  leds[unzigzag(x, y)] = color;
}

void addPixel(int x, int y, CRGB color) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
  leds[unzigzag(x, y)] += color;   // stops at 255
}

void fillCircle(float r, CRGB color) 
{
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      float dx = x - (WIDTH - 1) / 2.0f;
      float dy = y - (HEIGHT - 1) / 2.0f;
      if (dx * dx + dy * dy <= r * r) setPixel(x, y, color);
    }
  }
}
