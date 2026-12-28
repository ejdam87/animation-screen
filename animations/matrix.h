#pragma once
#include <FastLED.h>

constexpr int WIDTH = 16;
constexpr int HEIGHT = 16;
constexpr int NUM_LEDS = WIDTH * HEIGHT;

extern CRGB leds[NUM_LEDS];

void setPixel(int x, int y, CRGB color);
void addPixel(int x, int y, CRGB color);
void fillCircle(float r, CRGB color);
