#include <stdint.h>
#include <stdio.h>
#include <string.h>


#define X_SIZE 8
#define Y_SIZE 16
#define Z_SIZE 8
#define NUM_PIXELS_PER_STRIP 256
#define NUM_STRIPS 4

struct Color_RGB {
  uint8_t none;
  uint8_t g;
  uint8_t r;
  uint8_t b; // 32ビットアライメント用
};

#include "tvg_test.h"

extern "C" {

const uint8_t pts[] = {
    57, 15, 2,  59, 51, 47, 16, 52, 63, 12, 3,  26, 24, 55, 61, 58,
    20, 14, 17, 54, 44, 48, 53, 49, 38, 32, 40, 39, 4,  25, 33, 36,
    45, 42, 9,  5,  23, 8,  18, 60, 41, 19, 0,  1,  10, 7,  6,  29,
    30, 50, 28, 56, 31, 27, 13, 62, 34, 21, 46, 35, 37, 22, 43, 11,
};

Color_RGB hsv(uint8_t h, uint8_t s, uint8_t v) {
  Color_RGB out;
  if (s == 0) {
    out.r = v;
    out.g = v;
    out.b = v;
    return out;
  }

  uint8_t region = h / 43;
  uint8_t remainder = (h - (region * 43)) * 6;

  uint8_t p = (v * (255 - s)) >> 8;
  uint8_t q = (v * (255 - ((s * remainder) >> 8))) >> 8;
  uint8_t t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;

  switch (region) {
  case 0:
    out.r = v;
    out.g = t;
    out.b = p;
    break;
  case 1:
    out.r = q;
    out.g = v;
    out.b = p;
    break;
  case 2:
    out.r = p;
    out.g = v;
    out.b = t;
    break;
  case 3:
    out.r = p;
    out.g = q;
    out.b = v;
    break;
  case 4:
    out.r = t;
    out.g = p;
    out.b = v;
    break;
  default:
    out.r = v;
    out.g = p;
    out.b = q;
    break;
  }
  return out;
}

uint16_t state = 0;

uint32_t *test() {
  // render_tvg_usezero();
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);

  for (uint8_t i = 0; i < 64; i++) {
    uint8_t x = i & 0b111;
    uint8_t z = (i >> 3) & 0b111;
    if ((uint8_t(pts[i]*4 - state)) < 16) {
      pixels[xyz_to_pixel(x, ((pts[i]*4 - state)), z)] =
          hsv((state + (state >> 8)), 255, 255);
    }
  }
  state++;
  // render_tvg(scene3);

  return pixels32;
}
}
