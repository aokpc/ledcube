#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define X_SIZE 8
#define Y_SIZE 16
#define Z_SIZE 8
#define NUM_PIXELS_PER_STRIP 256
#define NUM_STRIPS 4

#include "tvg_lib.h"
#include "tvg_test.h"

extern "C" {

int16_t angle = 0;
int16_t line[] = {
    Q78TVG_LINEF(-4, 0, 0, 4, 0, 0, 1),
    Q78TVG_USECOLORF(255, 255, 255),
    Q78TVG_BALL(-4, 0, 0, 1),
    Q78TVG_BALL(-3.82, 2, 1.2, 1),
    Q78TVG_BALL(4, 0, 0, 1),
    Q78TVG_BALL(3.82, 2, -1.2, 1),
    Q78TVG_END,
};

uint32_t *test() {
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);
  render_tvg_usezero();

  for (uint8_t y = 0; y < 6; y++) {
    render_tvg_userotate(0, (angle * 10 + y * 96), 0);
    render_tvg_usetranslate(Q78INT(4), Q78INT(y * 3), Q78INT(4));
    tvg_curr_color = hsv((angle * 5 + y * 5), 255, 255);
    render_tvg(line);
  }
  angle++;

  return pixels32;
}
}
