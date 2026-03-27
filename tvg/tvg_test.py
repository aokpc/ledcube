import ctypes
import os
import subprocess
import sys
import numpy as np
import cv2
import time

# --- CppModule クラス (以前の回答のもの) ---
class CppModule:
    def __init__(self, cpp_file):
        self.cpp_file = cpp_file
        self.so_file = cpp_file.replace(".cpp", ".so")
        self._compile_if_needed()
        self.lib = ctypes.CDLL(os.path.abspath(self.so_file))

    def _compile_if_needed(self):
        if not os.path.exists(self.so_file) or \
            os.path.getmtime(self.cpp_file) > os.path.getmtime(self.so_file):
            print(f"Compiling {self.cpp_file}...")
            cmd = ["g++", "-O3", "-std=c++20", "-shared", "-fPIC", "-o", self.so_file, self.cpp_file]
            try:
                subprocess.check_call(cmd)
                print("Compilation successful.")
            except subprocess.CalledProcessError:
                print("Compilation failed!", file=sys.stderr)
                sys.exit(1)

    def get_function(self, name, restype, argtypes):
        func = getattr(self.lib, name)
        func.restype = restype
        func.argtypes = argtypes
        return func

flagrz = True
frame_anglez = 0

# 1. C++モジュールのロードとコンパイル
cpp = CppModule(sys.argv[1])
get_data = cpp.get_function("test", ctypes.POINTER(ctypes.c_uint32), [])

def main_loop():
    global flagrz,frame_anglez
    # --- メイン処理 ---

    # 2. データ取得
    TOTAL_ELEMENTS = 8 * 16 * 8
    ptr = get_data()

    # 3. ctypesポインタをNumPy配列に変換 (コピーせずにアクセス)
    # TOTAL_ELEMENTS個の uint32 配列として解釈
    raw_data = np.ctypeslib.as_array(ptr, shape=(TOTAL_ELEMENTS,))

    # 4. 投影用の画像バッファを用意 (3D透視投影)
    import math
    width, height = 800, 800
    image = np.zeros((height, width, 3), dtype=np.uint8)
    
    # 回転角度 (ラジアン) - 毎フレーム変化
    frame_angle = (time.time() * 50) % 360  # 毎秒50度回転
    angle_x = math.radians(0)   # X軸周り
    if flagrz:
        angle_y = math.radians(frame_angle)   # Y軸周り
        frame_anglez = frame_angle
    else:
        angle_y = math.radians(frame_anglez)
    angle_z = math.radians(0)   # Z軸周り
    # print(frame_angle)
    
    # 回転行列の計算
    cos_x, sin_x = math.cos(angle_x), math.sin(angle_x)
    cos_y, sin_y = math.cos(angle_y), math.sin(angle_y)
    cos_z, sin_z = math.cos(angle_z), math.sin(angle_z)
    
    def rotate_point(x, y, z):
        # Z軸周りの回転
        x0 = x * cos_z - y * sin_z
        y0 = x * sin_z + y * cos_z
        # Y軸周りの回転
        x1 = x0 * cos_y - z * sin_y
        z1 = x0 * sin_y + z * cos_y
        # X軸周りの回転
        y2 = y0 * cos_x - z1 * sin_x
        z2 = y0 * sin_x + z1 * cos_x
        return x1, y2, z2
    
    # カメラパラメータ
    focal_length = 400  # 焦点距離
    camera_z = 30  # カメラまでの距離
    
    def project_point(x, y, z):
        # 回転適用
        x_rot, y_rot, z_rot = rotate_point(float(x) - 3.5, float(y) - 7.5, float(z) - 3.5)
        # 透視投影
        if z_rot + camera_z > 0:
            scale = focal_length / (z_rot + camera_z) * 3
            screen_x = width / 2 + x_rot * scale
            screen_y = height / 2 - y_rot * scale
            return int(screen_x), int(screen_y), True
        return 0, 0, False

    # 5. 全要素をループして投影・描画
    for pos in range(TOTAL_ELEMENTS):
        # a. 座標の復元 (C++側の xyz_to_pixel と逆の演算)
        x = (pos >> 7) & 0x07  # 上位3bit
        y = (pos >> 3) & 0x0F  # 中間4bit
        z = pos & 0x07         # 下位3bit

        # b. GRBデータのデパッキング
        val = raw_data[pos]

        b = int((val>>24) & 0xFF)
        r = int((val >> 16) & 0xFF)
        g = int((val >> 8) & 0xFF)
        if (b|r|g) == 0:
            b=50
            r=50
            g=50
        color = (b, g, r)

        
        # c. 3D座標を2D画面座標に投影
        screen_x, screen_y, valid = project_point(x, y, z)
        
        if valid and 0 <= screen_x < width and 0 <= screen_y < height:
            # 小さな円を描画して点とする
            cv2.circle(image, (screen_x, screen_y), 3, color, -1)
    
    # ピクセルカウント出力
    total_pixels = np.count_nonzero(image)
    # print(f"Total pixels rendered: {total_pixels}", file=sys.stderr)
    
    # 7. 表示
    cv2.imshow("3D Projection (quit: Q) (stop: W)", image)
    key = cv2.waitKey(1) & 0xFF
    if key == ord('q'):
        cv2.destroyAllWindows()
        sys.exit(0)
    elif key == ord('w'):
        flagrz = not flagrz

for i in range(1024*1024):
    main_loop()