
#ifndef _TVG_LIB

#ifdef ARDUINO

#include <Arduino.h>

#else

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifndef min
#define min(a, b)                                                              \
  ({                                                                           \
    __typeof__(a) _a = (a);                                                    \
    __typeof__(b) _b = (b);                                                    \
    _a < _b ? _a : _b;                                                         \
  })
#endif
#ifndef max
#define max(a, b)                                                              \
  ({                                                                           \
    __typeof__(a) _a = (a);                                                    \
    __typeof__(b) _b = (b);                                                    \
    _a > _b ? _a : _b;                                                         \
  })
#endif

#endif

#ifndef X_SIZE

#define X_SIZE 8
#define Y_SIZE 16
#define Z_SIZE 8
#define NUM_PIXELS_PER_STRIP 256
#define NUM_STRIPS 4

#endif

struct Color_RGB {
  uint8_t none;
  uint8_t g;
  uint8_t r;
  uint8_t b; // 32ビットアライメント用
};

extern Color_RGB *pixels;
extern uint16_t xyz_to_pixel(uint8_t x, uint8_t y, uint8_t z);
extern void show();

// 15bit固定長小数 (Q6.8) 1bit符号+7bit整数+8bit小数
#define Q78(x) ((int16_t)((x) * 256.0f))
#define Q78INT(x) ((x) << 8)
#define Q78FLOAT(x) ((float)(x) / 256.0f)
#define Q78FLOOR(x) ((x) >> 8)
#define Q78ROUND(x) (((x) + 128) >> 8)
#define Q78MUL(x, y) (((int32_t)(x) * (int32_t)(y)) >> 8)
#define Q78SQR(x) Q78MUL((x), (x))
#define Q78DIV(x, y) (((int32_t)(x) << 8) / (y))

// Q78形式の平方根を計算する関数
static int16_t q78_sqrt(int16_t n) {
  if (n < 0)
    return 0; // 負の数の平方根は0とする
  // Q6.9 -> Q6.18 相当に拡張して精度を確保
  uint32_t num = (uint32_t)n << 8;
  uint32_t res = 0;
  // 32ビット数の最上位ビットから開始(1<<30)
  uint32_t bit = 1 << (15 * 2);

  while (bit > num) {
    bit >>= 2;
  }

  while (bit != 0) {
    if (num >= res + bit) {
      num -= res + bit;
      res = (res >> 1) + bit;
    } else {
      res >>= 1;
    }
    bit >>= 2;
  }
  // 結果はQ15.0形式なので、Q7.8形式に戻す
  return (int16_t)(res >> (15 - 8));
}
#define Q78SQRT(x) q78_sqrt(x)

#define Q78TVGOP(op) ((op) << 1 | 1)

#define Q78TVG_LINE Q78TVGOP(2)
#define Q78TVG_LINEF(x1, y1, z1, x2, y2, z2, r)                                \
  Q78TVG_LINE, Q78(x1), Q78(y1), Q78(z1), Q78(x2), Q78(y2), Q78(z2), Q78(r)

#define Q78TVG_SPHERE Q78TVGOP(3)
#define Q78TVG_BALL(x, y, z, r) Q78TVG_SPHERE, Q78(x), Q78(y), Q78(z), Q78(r)

#define Q78TVG_TRIANGLE Q78TVGOP(4)
#define Q78TVG_TRIANGLEF(x1, y1, z1, x2, y2, z2, x3, y3, z3, r)                \
  Q78TVG_TRIANGLE, Q78(x1), Q78(y1), Q78(z1), Q78(x2), Q78(y2), Q78(z2),       \
      Q78(x3), Q78(y3), Q78(z3), Q78(r)

#define Q78TVG_USECOLOR Q78TVGOP(100)
#define Q78TVG_USECOLORF(r, g, b) Q78TVG_USECOLOR, (r), (g), (b)

#define Q78TVG_USETRANSLATE Q78TVGOP(101)
#define Q78TVG_USETRANSLATEF(dx, dy, dz)                                       \
  Q78TVG_USETRANSLATE, Q78(dx), Q78(dy), Q78(dz)

#define Q78TVG_USESCALE Q78TVGOP(102)
#define Q78TVG_USESCALEF(tvg_sx, sy, sz)                                       \
  Q78TVG_USESCALE, Q78(tvg_sx), Q78(sy), Q78(sz)

#define Q78TVG_USEZERO Q78TVGOP(103)

#define Q78TVG_USEMATRIX Q78TVGOP(104)
#define Q78TVG_USEMATRIXF(xx, xy, xz, yx, yy, yz, zx, zy, zz)                  \
  Q78TVG_USEMATRIX, Q78(xx), Q78(xy), Q78(xz), Q78(yx), Q78(yy), Q78(yz),      \
      Q78(zx), Q78(zy), Q78(zz)

#define Q78TVG_USEROTATE Q78TVGOP(105)
#define Q78TVG_USEROTATEF(rx, ry, rz)                                          \
  Q78TVG_USEROTATE, Q78(rx), Q78(ry), Q78(rz)

#define Q78TVG_END Q78TVGOP(99)
#define Q78TVG_SHOW Q78TVGOP(98)

const int16_t _tvg_sin_arr[] = {
    0,   3,   6,   9,   12,  15,  18,  21,  25,  28,  31,  34,  37,  40,  43,
    47,  50,  53,  56,  59,  62,  65,  68,  72,  75,  78,  81,  84,  87,  90,
    93,  96,  99,  102, 106, 109, 112, 115, 118, 121, 124, 127, 130, 133, 136,
    139, 142, 145, 148, 151, 154, 157, 160, 163, 166, 169, 172, 175, 178, 181,
    184, 187, 190, 193, 195, 198, 201, 204, 207, 210, 213, 216, 218, 221, 224,
    227, 230, 233, 235, 238, 241, 244, 246, 249, 252, 255, 257, 260, 263, 265,
    268, 271, 273, 276, 279, 281, 284, 287, 289, 292, 294, 297, 299, 302, 304,
    307, 310, 312, 314, 317, 319, 322, 324, 327, 329, 332, 334, 336, 339, 341,
    343, 346, 348, 350, 353, 355, 357, 359, 362, 364, 366, 368, 370, 372, 375,
    377, 379, 381, 383, 385, 387, 389, 391, 393, 395, 397, 399, 401, 403, 405,
    407, 409, 411, 413, 414, 416, 418, 420, 422, 423, 425, 427, 429, 430, 432,
    434, 435, 437, 439, 440, 442, 443, 445, 447, 448, 450, 451, 453, 459, 455,
    457, 458, 460, 461, 462, 464, 465, 466, 468, 469, 470, 471, 473, 474, 475,
    476, 477, 478, 479, 481, 482, 483, 484, 485, 486, 487, 488, 489, 489, 490,
    491, 492, 493, 494, 495, 495, 496, 497, 498, 498, 499, 500, 500, 501, 502,
    502, 503, 503, 504, 504, 505, 505, 506, 506, 507, 507, 508, 508, 508, 509,
    509, 509, 510, 510, 510, 510, 511, 511, 511, 511, 511, 511, 511, 511, 511,
    511};

inline int16_t sin_q78(int16_t i) {
  // 負の値を扱うため、i の符号と大きさを分離
  int16_t abs_i = (i < 0) ? -i : i;
  int16_t sign = (i < 0) ? -1 : 1;

  // ルックアップテーブルは 0～π/2 の範囲で、256個のエントリ（Q78(0)～Q78(1)）
  // π ≈ 3.14159... → Q78(2) ≈ 804
  // sin の周期は Q78(4) ≈ 1608

  int16_t x = ((abs_i & 0b11111111));
  uint8_t y = (uint8_t)(abs_i >> 8) & 0x03; // 下位2ビット（周期内位置）

  int16_t result = 0;
  if (y == 0) {
    result = _tvg_sin_arr[x] >> 1;
  } else if (y == 1) {
    result = _tvg_sin_arr[255 - x] >> 1;
  } else if (y == 2) {
    result = -(_tvg_sin_arr[x] >> 1);
  } else if (y == 3) {
    result = -(_tvg_sin_arr[255 - x] >> 1);
  }
  return (sign > 0) ? result : -result;
}
inline int16_t cos_q78(int16_t i) { return sin_q78(i + Q78INT(1)); }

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

// 内部用のfor範囲指定
inline void tvg_get_int_range_Q78(int16_t a, int16_t r, int16_t *amax,
                                  int16_t *amin, int16_t vmax) {
  int16_t min_val = max(a - r, 0);
  int16_t max_val = min(a + r, vmax);
  *amin = Q78FLOOR(min_val);
  *amax = Q78FLOOR(max_val);
}

// 内部用のfor範囲指定
inline void tvg_get_int_range_Q78(int16_t a1, int16_t a2, int16_t r,
                                  int16_t *amax, int16_t *amin, int16_t vmax) {
  int16_t min_val = max(min(a1, a2) - r, 0);
  int16_t max_val = min(max(a1, a2) + r, vmax);
  *amin = Q78FLOOR(min_val);
  *amax = Q78FLOOR(max_val);
}

// 内部用のfor範囲指定
inline void tvg_get_int_range_Q78(int16_t a1, int16_t a2, int16_t a3, int16_t r,
                                  int16_t *amax, int16_t *amin, int16_t vmax) {
  int16_t min_val = max(min(a3, min(a1, a2)) - r, 0);
  int16_t max_val = min(max(a3, max(a1, a2)) + r, vmax);
  *amin = Q78FLOOR(min_val);
  *amax = Q78FLOOR(max_val);
}

// 内部用の線分描画関数
void tvg_draw_line_internal(int32_t x1, int32_t y1, int32_t z1, int32_t x2,
                            int32_t y2, int32_t z2, int16_t r,
                            Color_RGB color) {
  int16_t r2 = Q78SQR(r);
  int32_t vx = x2 - x1;
  int32_t vy = y2 - y1;
  int32_t vz = z2 - z1;
  int32_t len2 = (int32_t)vx * vx + (int32_t)vy * vy + (int32_t)vz * vz;
  len2 >>= 8; // Q78SQRと同等の処理

  if (len2 == 0)
    return; // 長さ0の線は描画しない

  int16_t xmax, xmin, ymax, ymin, zmax, zmin;
  tvg_get_int_range_Q78((int16_t)(x1 & 0xFFFF), (int16_t)(x2 & 0xFFFF), r,
                        &xmax, &xmin, Q78INT(X_SIZE));
  tvg_get_int_range_Q78((int16_t)(y1 & 0xFFFF), (int16_t)(y2 & 0xFFFF), r,
                        &ymax, &ymin, Q78INT(Y_SIZE));
  tvg_get_int_range_Q78((int16_t)(z1 & 0xFFFF), (int16_t)(z2 & 0xFFFF), r,
                        &zmax, &zmin, Q78INT(Z_SIZE));
  for (int16_t z = zmin; z < zmax; z += 1) {
    for (int16_t y = ymin; y < ymax; y += 1) {
      for (int16_t x = xmin; x < xmax; x += 1) {
        if (x < 0 || x >= X_SIZE || y < 0 || y >= Y_SIZE || z < 0 ||
            z >= Z_SIZE)
          continue;

        int32_t qx = Q78INT(x) + Q78(0.5);
        int32_t qy = Q78INT(y) + Q78(0.5);
        int32_t qz = Q78INT(z) + Q78(0.5);

        int32_t px = qx - x1;
        int32_t py = qy - y1;
        int32_t pz = qz - z1;

        int32_t dot = Q78MUL(px, vx) + Q78MUL(py, vy) + Q78MUL(pz, vz);

        if (dot < 0 || dot > len2) {
          continue;
        }

        // dist² = |p|² - (p·v)² / |v|²
        // p·v is Q78 format, (p·v)² is Q78² format, |v|² is Q78² format
        // So (p·v)² / |v|² is Q78² format
        int32_t dot_sq = ((int32_t)dot * dot);
        int32_t dist2_term = (int32_t)(dot_sq / len2);
        int32_t p2 = Q78SQR(px) + Q78SQR(py) + Q78SQR(pz);
        int32_t dist2 = p2 - dist2_term;

        if (dist2 <= r2) {
          pixels[xyz_to_pixel(x, y, z)] = color;
        }
      }
    }
  }
}

inline int32_t tvg_matrix3(int16_t x, int16_t y, int16_t z, int16_t mx,
                           int16_t my, int16_t mz) {
  return (Q78MUL(x, mx) + Q78MUL(y, my) + Q78MUL(z, mz));
}

static Color_RGB tvg_curr_color = {0, 0, 0, 0};
// 座標変換用の状態変数
static int16_t tvg_tx = Q78(0), tvg_ty = Q78(0), tvg_tz = Q78(0);
static int16_t tvg_sx = Q78(1), tvg_sy = Q78(1), tvg_sz = Q78(1);
static int16_t tvg_mxy = Q78(0), tvg_myz = Q78(0), tvg_mzx = Q78(0);
static int16_t tvg_mxz = Q78(0), tvg_myx = Q78(0), tvg_mzy = Q78(0);

inline void render_tvg_usecolor(const int16_t r, const int16_t g,
                                const int16_t b) {
  tvg_curr_color.r = r & 0xff;
  tvg_curr_color.g = g & 0xff;
  tvg_curr_color.b = b & 0xff;
}

inline void render_tvg_usecolor(const Color_RGB color) {
  tvg_curr_color = color;
}

inline void render_tvg_usetranslate(const int16_t tx, const int16_t ty,
                                    const int16_t tz) {
  tvg_tx = tx;
  tvg_ty = ty;
  tvg_tz = tz;
}

inline void render_tvg_usescale(const int16_t scale_x, const int16_t scale_y,
                                const int16_t scale_z) {
  tvg_sx = Q78MUL(tvg_sx, scale_x);
  tvg_mxy = Q78MUL(tvg_mxy, scale_y);
  tvg_mxz = Q78MUL(tvg_mxz, scale_z);

  tvg_myx = Q78MUL(tvg_myx, scale_x);
  tvg_sy = Q78MUL(tvg_sy, scale_y);
  tvg_myz = Q78MUL(tvg_myz, scale_z);

  tvg_mzx = Q78MUL(tvg_mzx, scale_x);
  tvg_mzy = Q78MUL(tvg_mzy, scale_y);
  tvg_sz = Q78MUL(tvg_sz, scale_z);
}

inline void render_tvg_usescale(const int16_t scale) {

  tvg_sx = Q78MUL(tvg_sx, scale);
  tvg_mxy = Q78MUL(tvg_mxy, scale);
  tvg_mxz = Q78MUL(tvg_mxz, scale);

  tvg_myx = Q78MUL(tvg_myx, scale);
  tvg_sy = Q78MUL(tvg_sy, scale);
  tvg_myz = Q78MUL(tvg_myz, scale);

  tvg_mzx = Q78MUL(tvg_mzx, scale);
  tvg_mzy = Q78MUL(tvg_mzy, scale);
  tvg_sz = Q78MUL(tvg_sz, scale);
}

inline void render_tvg_usezero() {
  tvg_curr_color.r = 0;
  tvg_curr_color.b = 0;
  tvg_curr_color.g = 0;
  tvg_tx = Q78(0), tvg_ty = Q78(0), tvg_tz = Q78(0);
  tvg_sx = Q78(1), tvg_sy = Q78(1), tvg_sz = Q78(1);
  tvg_mxy = Q78(0), tvg_myz = Q78(0), tvg_mzx = Q78(0);
  tvg_mxz = Q78(0), tvg_myx = Q78(0), tvg_mzy = Q78(0);
}

void render_tvg_userotate(const int16_t rx, const int16_t ry,
                          const int16_t rz) {
  int16_t sin_rz = sin_q78(rz);
  int16_t cos_rz = cos_q78(rz);
  // Y軸回転行列 (Pitch)
  int16_t sin_ry = sin_q78(ry);
  int16_t cos_ry = cos_q78(ry);
  // X軸回転行列 (Roll)
  int16_t sin_rx = sin_q78(rx);
  int16_t cos_rx = cos_q78(rx);

  // 回転行列 Rz * Ry * Rx を計算し、現在の行列を上書きする
  tvg_sx = Q78MUL(cos_rz, cos_ry);
  tvg_mxy = Q78MUL(cos_rz, Q78MUL(sin_ry, sin_rx)) - Q78MUL(sin_rz, cos_rx);
  tvg_mxz = Q78MUL(cos_rz, Q78MUL(sin_ry, cos_rx)) + Q78MUL(sin_rz, sin_rx);

  tvg_myx = Q78MUL(sin_rz, cos_ry);
  tvg_sy = Q78MUL(sin_rz, Q78MUL(sin_ry, sin_rx)) + Q78MUL(cos_rz, cos_rx);
  tvg_myz = Q78MUL(sin_rz, Q78MUL(sin_ry, cos_rx)) - Q78MUL(cos_rz, sin_rx);

  tvg_mzx = -sin_ry;
  tvg_mzy = Q78MUL(cos_ry, sin_rx);
  tvg_sz = Q78MUL(cos_ry, cos_rx);
}

inline void render_tvg_drawline(const int16_t _x1, const int16_t _y1,
                                const int16_t _z1, const int16_t _x2,
                                const int16_t _y2, const int16_t _z2,
                                const int16_t r) {

  int32_t x1 = tvg_matrix3(_x1, _y1, _z1, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
  int32_t y1 = tvg_matrix3(_x1, _y1, _z1, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
  int32_t z1 = tvg_matrix3(_x1, _y1, _z1, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;
  int32_t x2 = tvg_matrix3(_x2, _y2, _z2, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
  int32_t y2 = tvg_matrix3(_x2, _y2, _z2, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
  int32_t z2 = tvg_matrix3(_x2, _y2, _z2, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;
  tvg_draw_line_internal(x1, y1, z1, x2, y2, z2, r, tvg_curr_color);
}

void render_tvg_drawsphere(const int16_t x, const int16_t y, const int16_t z,
                           const int16_t r) {

  int32_t cx = tvg_matrix3(x, y, z, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
  int32_t cy = tvg_matrix3(x, y, z, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
  int32_t cz = tvg_matrix3(x, y, z, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;

  int16_t r2 = Q78SQR(r);
  int16_t xmax, xmin, ymax, ymin, zmax, zmin;
  tvg_get_int_range_Q78((int16_t)(cx & 0xFFFF), r, &xmax, &xmin,
                        Q78INT(X_SIZE));
  tvg_get_int_range_Q78((int16_t)(cy & 0xFFFF), r, &ymax, &ymin,
                        Q78INT(Y_SIZE));
  tvg_get_int_range_Q78((int16_t)(cz & 0xFFFF), r, &zmax, &zmin,
                        Q78INT(Z_SIZE));
  for (int16_t z = zmin; z < zmax; z += 1) {
    for (int16_t y = ymin; y < ymax; y += 1) {
      for (int16_t x = xmin; x < xmax; x += 1) {
        if (x < 0 || x >= X_SIZE || y < 0 || y >= Y_SIZE || z < 0 ||
            z >= Z_SIZE)
          continue;
        int32_t dx = (Q78INT(x) + Q78(0.5)) - cx;
        int32_t dy = (Q78INT(y) + Q78(0.5)) - cy;
        int32_t dz = (Q78INT(z) + Q78(0.5)) - cz;
        if (Q78SQR(dx) + Q78SQR(dy) + Q78SQR(dz) <= r2) {
          pixels[xyz_to_pixel(x, y, z)] = tvg_curr_color;
        }
      }
    }
  }
}

// 3D描画命令を解釈してレンダリングする
void render_tvg(const int16_t *cmd) {

  while (true) {
    int16_t op = *cmd++;
    if ((op & 1) == 0)
      break; // データのはずの場所にOPが来た=終端

    op >>= 1;

    switch (op) {
    case 98: // SHOW
      show();
      return;

    case 99: // END
      return;

    case 100: { // USECOLOR
      uint16_t r = *cmd++;
      uint16_t g = *cmd++;
      uint16_t b = *cmd++;

      tvg_curr_color.r = r & 0xff;
      tvg_curr_color.g = g & 0xff;
      tvg_curr_color.b = b & 0xff;
      break;
    }
    case 101: { // USETRANSLATE
      tvg_tx = *cmd++;
      tvg_ty = *cmd++;
      tvg_tz = *cmd++;
      break;
    }
    case 102: { // USESCALE
      int16_t scale_x = *cmd++;
      int16_t scale_y = *cmd++;
      int16_t scale_z = *cmd++;

      // 現在の行列の各列にスケール値を乗算する
      tvg_sx = Q78MUL(tvg_sx, scale_x);
      tvg_mxy = Q78MUL(tvg_mxy, scale_y);
      tvg_mxz = Q78MUL(tvg_mxz, scale_z);

      tvg_myx = Q78MUL(tvg_myx, scale_x);
      tvg_sy = Q78MUL(tvg_sy, scale_y);
      tvg_myz = Q78MUL(tvg_myz, scale_z);

      tvg_mzx = Q78MUL(tvg_mzx, scale_x);
      tvg_mzy = Q78MUL(tvg_mzy, scale_y);
      tvg_sz = Q78MUL(tvg_sz, scale_z);
      break;
    }
    case 103: { // USEZERO
      tvg_curr_color.r = 0;
      tvg_curr_color.b = 0;
      tvg_curr_color.g = 0;
      tvg_tx = Q78(0), tvg_ty = Q78(0), tvg_tz = Q78(0);
      tvg_sx = Q78(1), tvg_sy = Q78(1), tvg_sz = Q78(1);
      tvg_mxy = Q78(0), tvg_myz = Q78(0), tvg_mzx = Q78(0);
      tvg_mxz = Q78(0), tvg_myx = Q78(0), tvg_mzy = Q78(0);
      break;
    }
    case 104: { // USEMATRIX
      tvg_sx = *cmd++;
      tvg_mxy = *cmd++;
      tvg_mxz = *cmd++;

      tvg_myx = *cmd++;
      tvg_sy = *cmd++;
      tvg_myz = *cmd++;

      tvg_mzx = *cmd++;
      tvg_mzy = *cmd++;
      tvg_sz = *cmd++;
      break;
    }
    case 105: { // USEROTATE
      int16_t rx = *cmd++;
      int16_t ry = *cmd++;
      int16_t rz = *cmd++;

      // Z軸回転行列 (Yaw)
      int16_t sin_rz = sin_q78(rz);
      int16_t cos_rz = cos_q78(rz);
      // Y軸回転行列 (Pitch)
      int16_t sin_ry = sin_q78(ry);
      int16_t cos_ry = cos_q78(ry);
      // X軸回転行列 (Roll)
      int16_t sin_rx = sin_q78(rx);
      int16_t cos_rx = cos_q78(rx);

      // 回転行列 Rz * Ry * Rx を計算し、現在の行列を上書きする
      tvg_sx = Q78MUL(cos_rz, cos_ry);
      tvg_mxy = Q78MUL(cos_rz, Q78MUL(sin_ry, sin_rx)) - Q78MUL(sin_rz, cos_rx);
      tvg_mxz = Q78MUL(cos_rz, Q78MUL(sin_ry, cos_rx)) + Q78MUL(sin_rz, sin_rx);

      tvg_myx = Q78MUL(sin_rz, cos_ry);
      tvg_sy = Q78MUL(sin_rz, Q78MUL(sin_ry, sin_rx)) + Q78MUL(cos_rz, cos_rx);
      tvg_myz = Q78MUL(sin_rz, Q78MUL(sin_ry, cos_rx)) - Q78MUL(cos_rz, sin_rx);

      tvg_mzx = -sin_ry;
      tvg_mzy = Q78MUL(cos_ry, sin_rx);
      tvg_sz = Q78MUL(cos_ry, cos_rx);
      break;
    }
    case 2: { // LINE
      int16_t _x1 = *cmd++;
      int16_t _y1 = *cmd++;
      int16_t _z1 = *cmd++;
      int16_t _x2 = *cmd++;
      int16_t _y2 = *cmd++;
      int16_t _z2 = *cmd++;

      int32_t x1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t y1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t z1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;
      int32_t x2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t y2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t z2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;

      int16_t r = *cmd++; // 半径はスケールしない
      tvg_draw_line_internal(x1, y1, z1, x2, y2, z2, r, tvg_curr_color);
      break;
    }
    case 3: { // SPHERE
      int16_t _x1 = *cmd++;
      int16_t _y1 = *cmd++;
      int16_t _z1 = *cmd++;
      int32_t cx =
          tvg_matrix3(_x1, _y1, _z1, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t cy =
          tvg_matrix3(_x1, _y1, _z1, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t cz =
          tvg_matrix3(_x1, _y1, _z1, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;

      int16_t r = *cmd++; // 半径はスケールしない
      int16_t r2 = Q78SQR(r);
      int16_t xmax, xmin, ymax, ymin, zmax, zmin;
      tvg_get_int_range_Q78((int16_t)(cx & 0xFFFF), r, &xmax, &xmin,
                            Q78INT(X_SIZE));
      tvg_get_int_range_Q78((int16_t)(cy & 0xFFFF), r, &ymax, &ymin,
                            Q78INT(Y_SIZE));
      tvg_get_int_range_Q78((int16_t)(cz & 0xFFFF), r, &zmax, &zmin,
                            Q78INT(Z_SIZE));
      for (int16_t z = zmin; z < zmax; z += 1) {
        for (int16_t y = ymin; y < ymax; y += 1) {
          for (int16_t x = xmin; x < xmax; x += 1) {
            if (x < 0 || x >= X_SIZE || y < 0 || y >= Y_SIZE || z < 0 ||
                z >= Z_SIZE)
              continue;
            int32_t dx = (Q78INT(x) + Q78(0.5)) - cx;
            int32_t dy = (Q78INT(y) + Q78(0.5)) - cy;
            int32_t dz = (Q78INT(z) + Q78(0.5)) - cz;
            if (Q78SQR(dx) + Q78SQR(dy) + Q78SQR(dz) <= r2) {
              pixels[xyz_to_pixel(x, y, z)] = tvg_curr_color;
            }
          }
        }
      }
      break;
    }
    case 4: { // TRIANGLE (面を描画)

      int16_t _x1 = *cmd++;
      int16_t _y1 = *cmd++;
      int16_t _z1 = *cmd++;
      int16_t _x2 = *cmd++;
      int16_t _y2 = *cmd++;
      int16_t _z2 = *cmd++;
      int16_t _x3 = *cmd++;
      int16_t _y3 = *cmd++;
      int16_t _z3 = *cmd++;

      int32_t x1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t y1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t z1 =
          tvg_matrix3(_x1, _y1, _z1, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;
      int32_t x2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t y2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t z2 =
          tvg_matrix3(_x2, _y2, _z2, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;
      int32_t x3 =
          tvg_matrix3(_x3, _y3, _z3, tvg_sx, tvg_mxy, tvg_mxz) + tvg_tx;
      int32_t y3 =
          tvg_matrix3(_x3, _y3, _z3, tvg_myx, tvg_sy, tvg_myz) + tvg_ty;
      int32_t z3 =
          tvg_matrix3(_x3, _y3, _z3, tvg_mzx, tvg_mzy, tvg_sz) + tvg_tz;

      // 辺ベクトル
      int32_t v1x = x2 - x1, v1y = y2 - y1, v1z = z2 - z1;
      int32_t v2x = x3 - x1, v2y = y3 - y1, v2z = z3 - z1;

      // 法線ベクトル (外積)
      int32_t nx = Q78MUL(v1y, v2z) - Q78MUL(v1z, v2y);
      int32_t ny = Q78MUL(v1z, v2x) - Q78MUL(v1x, v2z);
      int32_t nz = Q78MUL(v1x, v2y) - Q78MUL(v1y, v2x);
      int64_t n_len2 = (int64_t)nx * nx + (int64_t)ny * ny + (int64_t)nz * nz;
      n_len2 >>= 8; // Q78SQR と同等
      if (n_len2 == 0)
        break; // 縮退した三角形

      int16_t r = *cmd++; // 面の厚み

      int16_t xmax, xmin, ymax, ymin, zmax, zmin;
      tvg_get_int_range_Q78((int16_t)(x1 & 0xFFFF), (int16_t)(x2 & 0xFFFF),
                            (int16_t)(x3 & 0xFFFF), r, &xmax, &xmin,
                            Q78INT(X_SIZE));
      tvg_get_int_range_Q78((int16_t)(y1 & 0xFFFF), (int16_t)(y2 & 0xFFFF),
                            (int16_t)(y3 & 0xFFFF), r, &ymax, &ymin,
                            Q78INT(Y_SIZE));
      tvg_get_int_range_Q78((int16_t)(z1 & 0xFFFF), (int16_t)(z2 & 0xFFFF),
                            (int16_t)(z3 & 0xFFFF), r, &zmax, &zmin,
                            Q78INT(Z_SIZE));

      for (int16_t z = zmin; z < zmax; z += 1) {
        for (int16_t y = ymin; y < ymax; y += 1) {
          for (int16_t x = xmin; x < xmax; x += 1) {
            if (x < 0 || x >= X_SIZE || y < 0 || y >= Y_SIZE || z < 0 ||
                z >= Z_SIZE)
              continue;
            int32_t qx = Q78INT(x) + Q78(0.5);
            int32_t qy = Q78INT(y) + Q78(0.5);
            int32_t qz = Q78INT(z) + Q78(0.5);

            int32_t px = qx - x1, py = qy - y1, pz = qz - z1;

            // 1. 点が面上にあるかチェック (点と平面の距離)
            // dist = (p - p1) · n / |n|
            // dist² <= r² × |n|² の判定
            int64_t dot_pn =
                (int64_t)px * nx + (int64_t)py * ny + (int64_t)pz * nz;
            int64_t dist_abs_sq = (dot_pn * dot_pn) >> 8; // (Q78)² を正規化
            int64_t r_sq_n_len2 = (int64_t)r * r * n_len2;

            if (dist_abs_sq > r_sq_n_len2)
              continue;

            // 2. バリセントリック座標で三角形内判定（投影を使わない直接判定）
            // 3つの頂点に対してそれぞれ外積を計算
            // (pi - p1) × (p - pi) の法線方向成分を見る

            // edge1: x1 -> x2
            int32_t edge1x = x2 - x1, edge1y = y2 - y1, edge1z = z2 - z1;
            // edge2: x2 -> x3
            int32_t edge2x = x3 - x2, edge2y = y3 - y2, edge2z = z3 - z2;
            // edge3: x3 -> x1
            int32_t edge3x = x1 - x3, edge3y = y1 - y3, edge3z = z1 - z3;

            // 点から各頂点までのベクトル
            int32_t p1 = px, p1y = py, p1z = pz;                 // p - x1
            int32_t p2x = qx - x2, p2y = qy - y2, p2z = qz - z2; // p - x2
            int32_t p3x = qx - x3, p3y = qy - y3, p3z = qz - z3; // p - x3

            // 外積 edge × point
            int64_t cross1x = (int64_t)edge1y * p1z - (int64_t)edge1z * p1y;
            int64_t cross1y = (int64_t)edge1z * p1 - (int64_t)edge1x * p1z;
            int64_t cross1z = (int64_t)edge1x * p1y - (int64_t)edge1y * p1;

            int64_t cross2x = (int64_t)edge2y * p2z - (int64_t)edge2z * p2y;
            int64_t cross2y = (int64_t)edge2z * p2x - (int64_t)edge2x * p2z;
            int64_t cross2z = (int64_t)edge2x * p2y - (int64_t)edge2y * p2x;

            int64_t cross3x = (int64_t)edge3y * p3z - (int64_t)edge3z * p3y;
            int64_t cross3y = (int64_t)edge3z * p3x - (int64_t)edge3x * p3z;
            int64_t cross3z = (int64_t)edge3x * p3y - (int64_t)edge3y * p3x;

            // 法線との内積を計算
            int64_t dot1 = (int64_t)nx * cross1x + (int64_t)ny * cross1y +
                           (int64_t)nz * cross1z;
            int64_t dot2 = (int64_t)nx * cross2x + (int64_t)ny * cross2y +
                           (int64_t)nz * cross2z;
            int64_t dot3 = (int64_t)nx * cross3x + (int64_t)ny * cross3y +
                           (int64_t)nz * cross3z;

            // 3つの内積がすべて同じ符号なら内部
            int32_t inside = 1;
            if ((dot1 >= 0 && dot2 >= 0 && dot3 >= 0) ||
                (dot1 <= 0 && dot2 <= 0 && dot3 <= 0)) {
              inside = 1;
            } else {
              inside = 0;
            }

            if (inside) {
              pixels[xyz_to_pixel(x, y, z)] = tvg_curr_color;
            }
          }
        }
      }
      break;
    }
    default: // 不明なコマンドは無視して終端
      return;
    }
  }
}

#define _TVG_LIB

#endif