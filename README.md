# LEDCUBE

## ledcube_rp2040

rp2040(raspberry pi pico)でledキューブを制御するためのライブラリ及びコード

Programmable I/O(pio)を使用して高効率にLEDを制御する

## tvg

Three Scalable Vector Graphics,SVGから名前をパクった下位互換的なライブラリ

line(円柱),sphere(球),triangle(三角形)を表示し,回転並行移動と拡大縮小,固定小数点小数(7bit.8bit)の計算を行う

### example

3次元図形を定義し、描画関数を呼び出して描画する

```c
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
render_tvg(scene1);
```

### test

```sh
python tvg/tvg_test.py tvg/tvg_test_FILENAME.cpp
```
