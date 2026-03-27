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
    Q78TVG_USETRANSLATEF(4, 4, 4),
    Q78TVG_USECOLORF(255, 0, 0),
    Q78TVG_LINEF(4, 0, 0, -4, 0, 0, 1),   //
    Q78TVG_LINEF(0, 4, 0, 0, -4, 0, 1),   //
    Q78TVG_LINEF(3, 0, 0, 3, -4, 0, 1),   //
    Q78TVG_LINEF(-3, 0, 0, -3, 4, 0, 1),  //
    Q78TVG_LINEF(0, 3, 0, 4, 3, 0, 1),    //
    Q78TVG_LINEF(0, -3, 0, -4, -3, 0, 1), //
    Q78TVG_END,                           // 終端マーカー
};
const int16_t scene2[] = {
    Q78TVG_USETRANSLATEF(0, 0, 0),
    Q78TVG_USECOLORF(255, 0, 0),
    Q78TVG_BALL(4, 12, 4, 3),
};


int16_t angle = 0;
uint8_t hsvh = 0;
int8_t state = -1;

uint32_t *test() {
  render_tvg_usezero();
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);
  
  render_tvg(scene1);
  render_tvg(scene2);

  return pixels32;
}
}
