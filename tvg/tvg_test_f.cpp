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

const int16_t scene1[] = {
    Q78TVG_USEZERO,
    Q78TVG_USECOLORF(255, 255, 255),
    Q78TVG_BALL(1.5, 8.5, 4.5, 1.5),                 // head
    Q78TVG_LINEF(1.5, 2, 4.5, 1.5, 7, 4.5, 0.5),     // body
    Q78TVG_LINEF(1.5, 5.5, 3.5, 1.5, 5.5, 5.5, 0.5), // arm_0
    Q78TVG_LINEF(0.5, 1.5, 4.5, 0.5, 0.5, 4.5, 0.5), // leg_1
    Q78TVG_LINEF(2.5, 1.5, 4.5, 2.5, 0.5, 4.5, 0.5), // leg_2
    Q78TVG_USETRANSLATEF(1.5, 5.5, 4.5),
    Q78TVG_END, // 終端マーカー
};

const int16_t scene2[] = {
    Q78TVG_LINEF(0, 0, -1, 5, 0, -1, 0.6), // arm_1
    Q78TVG_LINEF(0, 0, 1, 5, 0, 1, 0.6),   // arm_2
    Q78TVG_END,
};
const int16_t scene3[] = {
    Q78TVG_LINEF(5, -1, 0, 7, 7, 0, 0.6), // SHINAI
    Q78TVG_END,                           // 終端マーカー
};

int16_t angle = 0;
uint8_t hsvh = 0;
int8_t state = -1;

uint32_t *test() {
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);

  // printf("Angle: %d (Q78) = %.4f rad\n", angle, (float)angle / 256.0f);
  angle += (Q78(0.04)) * state;

  if (angle > Q78(1)) {
    state = -3;
  } else if (angle < 0) {
    state = 1;
  }
  render_tvg(scene1);

  render_tvg_userotate(0, 0, angle);

  render_tvg(scene2);
  tvg_curr_color = hsv(hsvh++, 255, 255);
  render_tvg(scene3);

  return pixels32;
}
}
