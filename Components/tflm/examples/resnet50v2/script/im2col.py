#!/bin/env python3

from PIL import Image, ImageDraw
import numpy as np
import cv2
import sys

def load_img_data(img):
    img = cv2.imread(img)
    x_test = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
    H, W, _ = img.shape
    print("img.shape is (%d %d)" % (H, W))

    x_test = cv2.resize(x_test, (224, 224)).astype(np.float32)
    x_test = x_test.astype(np.uint8)

    print(f"x_test.shape is {x_test.shape}")
 
    return x_test

def im2col(data, c_file):
    # np.set_printoptions(threshold=sys.maxsize)
    test = list(data.flatten())
    with open (c_file, 'w') as f:
        header_line = "unsigned char imgArray[" + str(len(test)) + "]" + " {\n"
        f.write(header_line)
        
        # 遍历数组，每次处理12个元素
        for i in range(0, len(test), 12):
            # 获取当前行的12个元素（最后一个块可能少于12个元素）
            chunk = test[i:i+12]
            # 将这一行格式化为C语言数组元素的形式
            line = ", ".join([str(hex(x)) for x in chunk])
            line += ","
            # 写入这一行到文件
            f.write(f"    {line}\n")

        # 完成数组声明
        f.write("};\n")

if __name__ == "__main__":
    x_test = load_img_data("ILSVRC2012_val_00026100.JPEG")
    c_file = "test_image_provider.cc"
    im2col(x_test, c_file)

