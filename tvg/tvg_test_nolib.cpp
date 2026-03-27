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

const uint8_t scene1[] = {
    0b00010000, //
    0b00101100, //
    0b01010010, //
    0b10100001, //
    0b01010011, //
};

int16_t angle = 0;
uint8_t hsvh = 0;
int8_t state = -1;

uint32_t *test() {
  // render_tvg_usezero();
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);
  
  for (uint8_t i = 0; i < 5; i++) {
    uint8_t s = scene1[i];
    for (uint8_t j = 0; j < 8; j++) {
      if (s >> j & 1) {
        pixels[xyz_to_pixel(j, 6 - i, 4)] = {255, 255, 255, 255};
      }
    }
  }
  // render_tvg(scene3);

  return pixels32;
}
}
