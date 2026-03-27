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
    Q78TVG_LINEF(4, 8, 0, 4, 8, 8, 1),

    Q78TVG_USECOLORF(0, 255, 255), // 色: White
    Q78TVG_END,                    // 終端マーカー
};

const int16_t scene2[] = {
    Q78TVG_USETRANSLATEF(4, 8, 0),
    Q78TVG_LINEF(0, 4, 0, 0, -4, 0, 1),

    Q78TVG_USECOLORF(255, 0, 255), // 色
    Q78TVG_BALL(4, 4, 5, 4),

    Q78TVG_USECOLORF(255, 255, 0), // 色
    Q78TVG_BALL(-4, -4, 5, 4),

    Q78TVG_END, // 終端マーカー
};

int16_t angle = 0;

uint32_t *test() {
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);

  int16_t scene_rt[] = {
      Q78TVG_USEROTATE,
      0,
      0,
      angle,
  }; // rz に角度を設定
  // printf("Angle: %d (Q78) = %.4f rad\n", angle, (float)angle / 256.0f);
  angle += Q78(0.05); // 毎回 16 ずつ増加 (= Q78(0.0625) ≈ 2π/360 度)

  render_tvg(scene1);
  render_tvg(scene_rt);
  render_tvg(scene2);
  return pixels32;
}
}
