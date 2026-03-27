#include <Arduino.h>
#include <hardware/clocks.h>
#include <hardware/dma.h>
#include <hardware/pio.h>
#include <string.h>

#include "ws2812.pio.h"

#define X_SIZE 8
#define Y_SIZE 16
#define Z_SIZE 8
#define NUM_PIXELS_PER_STRIP 256
#define NUM_STRIPS 4

#include "tvg_lib.h"

// pinとキューブの配置
const uint8_t index_map[Z_SIZE / 4][X_SIZE / 4] = {
  { 2, 3 },
  { 1, 0 },
};

// pin
const uint8_t pins[] = { 12, 13, 14, 15 };
const bool is_left[sizeof(pins) / sizeof(uint8_t)] = { false, true, false,
                                                       false };

// 各ストリップのピクセルデータを格納する配列
uint32_t pixels32[NUM_STRIPS * NUM_PIXELS_PER_STRIP];
uint32_t pixels32_sub[NUM_STRIPS * NUM_PIXELS_PER_STRIP];
Color_RGB *pixels;
uint32_t *pixels32ptr;

// pio
PIO pio = pio0;
int dma_channels[NUM_STRIPS];

void switch_pixel_array() {
  static uint8_t pix_mode = 0;
  if (pix_mode == 0) {
    pix_mode = 1;
    pixels = (Color_RGB *)pixels32;
    pixels32ptr = pixels32_sub;
  } else {
    pix_mode = 0;
    pixels = (Color_RGB *)pixels32_sub;
    pixels32ptr = pixels32;
  }
}

// 全てのLEDストリップの表示を更新する
void show() {
  switch_pixel_array();
  for (int i = 0; i < NUM_STRIPS; i++) {
    dma_channel_wait_for_finish_blocking(dma_channels[i]);
    dma_channel_set_read_addr(dma_channels[i],
                              pixels32ptr + (i * NUM_PIXELS_PER_STRIP), true);
  }
}

/*
uint8_t FRAME_RULE_BY_Y[4][16] = {
  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
  { 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16 },
  { 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47 },
  { 63, 62, 61, 60, 59, 58, 57, 56, 55, 54, 53, 52, 51, 50, 49, 48 }
};
*/
uint16_t xyz_to_pixel(uint8_t x, uint8_t y, uint8_t z) {
  uint16_t cube = index_map[z / 4][x / 4];
  x = x % 4;
  z = z % 4;
  if (is_left[cube]) {
    x = 3 - x;
  }
  return cube * NUM_PIXELS_PER_STRIP + z * 64 + ((x % 2 == 0) ? (x * 16 + y) : (x * 16 + (15 - y)));
}

///////////////////// ここから描画設定(test_tvgからコピペ可)

const int16_t scene1[] = {
  Q78TVG_USECOLORF(255, 255, 255),
  Q78TVG_BALL(1.5, 8.5, 5.5, 1.5),                  // head
  Q78TVG_LINEF(1.5, 3.5, 5.5, 1.5, 7, 4.5, 0.5),      // body
  Q78TVG_LINEF(1.5, 5.5, 4.5, 1.5, 5.5, 6.5, 0.5),  // arm_0
  Q78TVG_LINEF(1.5, 2.5, 6.5, 1.5, 0.5, 6.5, 0.5),  // leg_1
  Q78TVG_LINEF(1.5, 2.5, 4.5, 1.5, 0.5, 4.5, 0.5),  // leg_2
  Q78TVG_USETRANSLATEF(1.5, 5.5, 5.5),
  Q78TVG_END,  // 終端マーカー
};

const int16_t scene2[] = {
  Q78TVG_LINEF(0, 0, -1, 5, 0, -1, 0.6),  // arm_1
  Q78TVG_LINEF(0, 0, 1, 5, 0, 1, 0.6),    // arm_2
  Q78TVG_END,
};
const int16_t scene3[] = {
  Q78TVG_LINEF(5, -1, 0, 7, 7, 0, 0.6),  // SHINAI
  Q78TVG_END,                            // 終端マーカー
};

int16_t angle = 0;
uint8_t hsvh = 0;
int8_t state = -1;

void loop() {
  memset(pixels, 0, sizeof(pixels32[0]) * NUM_STRIPS * NUM_PIXELS_PER_STRIP);

  angle += (Q78(0.04)) * state;

  if (angle > Q78(1)) {
    state = -3;
  } else if (angle < 0) {
    state = 1;
  }

  render_tvg_usezero();

  render_tvg(scene1);
  render_tvg_userotate(0, 0, angle);
  render_tvg(scene2);
  tvg_curr_color = hsv(hsvh++, 255, 255);
  render_tvg(scene3);

///////////////////// ここまで描画設定

  show();
  delay(10);
}

void setup() {
  Serial.begin(115200);
  uint offset = pio_add_program(pio, &ws2812_program);
  switch_pixel_array();
  for (int i = 0; i < NUM_STRIPS; i++) {
    // PIOステートマシンを初期化
    ws2812_program_init(pio, i, offset, pins[i], 800000, false);

    // DMAチャンネルを確保
    dma_channels[i] = dma_claim_unused_channel(true);
    dma_channel_config c = dma_channel_get_default_config(dma_channels[i]);

    // DMA設定
    channel_config_set_transfer_data_size(&c, DMA_SIZE_32);  // 32ビット転送
    channel_config_set_read_increment(&c,
                                      true);        // 読み取りアドレスをインクリメント
    channel_config_set_write_increment(&c, false);  // 書き込みアドレスは固定
    channel_config_set_dreq(
      &c, pio_get_dreq(pio, i, true));  // PIOのTX FIFOが空いたら転送

    dma_channel_configure(dma_channels[i], &c,
                          &pio->txf[i],          // 書き込み先: PIOのTX FIFO
                          NULL,                  // 読み取り元: 後でshow()で設定
                          NUM_PIXELS_PER_STRIP,  // 転送回数
                          false                  // すぐには開始しない
    );
  }
}