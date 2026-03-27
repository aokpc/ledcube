
#define X_SIZE 8
#define Y_SIZE 16
#define Z_SIZE 8
#define NUM_PIXELS_PER_STRIP 256
#define NUM_STRIPS 4
uint32_t pixels32[NUM_STRIPS * NUM_PIXELS_PER_STRIP];
Color_RGB *pixels = (Color_RGB *)pixels32;
void show(){};
uint16_t xyz_to_pixel(uint8_t x, uint8_t y, uint8_t z) {
  return x << 7 | y << 3 | z;
}