#pragma once
#include <stdint.h>
#include "matrix.h"


class Animation
{
public:
  virtual ~Animation() = default;
  virtual void start() {}                           // reset state
  virtual void draw(uint32_t t, uint32_t dt) = 0;   // ms since start, ms since last frame
};


class Pulse : public Animation
{
  CRGB color;
public:
  Pulse(CRGB c) : color(c) {}
  void draw(uint32_t t, uint32_t dt) override
  {
    FastLED.clear();
    fillCircle(4.5f + 3.5f * sinf(t * 0.003f), color);
  }
};


class Rain : public Animation
{
  float y[WIDTH];
  float speed[WIDTH];   // rows per ms
  void reset(int x) {
    y[x] = -random(0, HEIGHT);
    speed[x] = random(5, 20) / 1000.0f;
  }
public:
  void start() override
  {
    for (int x = 0; x < WIDTH; x++) reset(x);
  }
  void draw(uint32_t t, uint32_t dt) override {
    fadeToBlackBy(leds, NUM_LEDS, 50);   // leaves a trail
    for (int x = 0; x < WIDTH; x++)
    {
      y[x] += speed[x] * dt;
      if (y[x] >= HEIGHT) reset(x);
      setPixel(x, (int)floorf(y[x]), CRGB::Blue);
    }
  }
};


class LivingFire : public Animation {
  const uint32_t (*img)[WIDTH];

  CRGB at(int x, int y) {
    return CRGB(img[y][constrain(x, 0, WIDTH - 1)]);
  }

  // colour at a fractional x: mix of the two neighbouring pixels
  CRGB sample(float x, int y) {
    int x0 = (int)floorf(x);
    return blend(at(x0, y), at(x0 + 1, y), (uint8_t)((x - x0) * 255));
  }
  struct Spark {
    float x, y;          // position
    float vx, vy;        // speed in pixels per ms
    uint32_t age, life;  // ms; dead when age >= life
  };
  static const int MAX_SPARKS = 12;
  Spark sparks[MAX_SPARKS] = {};
  uint32_t nextSpark = 0;

  void spawnSpark() {
    for (Spark& s : sparks) {
      if (s.age < s.life) continue;            // slot in use
      for (int i = 0; i < 10; i++) {           // look for a burning pixel
        int x = random(0, WIDTH);
        int y = random(0, HEIGHT);
        if (at(x, y).getAverageLight() < 40) continue;
        s.x = x;
        s.y = y;
        s.vx = random(-20, 21) / 10000.0f;     // -2 to 2 pixels/s
        s.vy = random(5, 13) / 1000.0f;        // 5 to 12 pixels/s
        s.age = 0;
        s.life = random(500, 1800);
        return;
      }
      return;
    }
  }

  void drawSparks(uint32_t t, uint32_t dt) {
    if (t >= nextSpark) {
      spawnSpark();
      nextSpark = t + random(80, 350);
    }
    for (int i = 0; i < MAX_SPARKS; i++) {
      Spark& s = sparks[i];
      if (s.age >= s.life) continue;

      s.age += dt;
      s.x += s.vx * dt;
      s.y -= s.vy * dt;                        // up = smaller y
      if (s.age >= s.life || s.y < 0) {
        s.life = 0;                            // dead, slot is free
        continue;
      }

      float fade = 1.0f - (float)s.age / s.life;
      int flicker = constrain((inoise8(s.age * 4, i * 1000) - 60) * 2, 60, 255);
      CRGB c(255, 160, 40);
      c.nscale8((uint8_t)(fade * flicker));
      addPixel((int)floorf(s.x), (int)floorf(s.y), c);
    }
  }

public:
  LivingFire(const uint32_t (*image)[WIDTH]) : img(image) {}

  void start() override {
    for (Spark& s : sparks) s.age = s.life = 0;
    nextSpark = 0;
  }

  void draw(uint32_t t, uint32_t dt) override {
    for (int y = 0; y < HEIGHT; y++) {
      // sway: none at the bottom, strongest at the top
      float height = (HEIGHT - 1 - y) / (float)(HEIGHT - 1);
      float n = (inoise8(y * 50 + t / 4, t / 8) - 128) / 128.0f;
      float shift = n * 3.0f * height;

      for (int x = 0; x < WIDTH; x++) {
        CRGB c = sample(x + shift, y);
        // flicker: noise moving upward
        uint8_t brightness = qadd8(inoise8(x * 60, y * 60 + t / 3, t / 10), 60);
        c.nscale8(brightness);
        setPixel(x, y, c);
      }
    }

    drawSparks(t, dt);
  }
};
