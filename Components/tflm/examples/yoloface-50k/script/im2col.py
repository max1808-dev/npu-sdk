#!/bin/env python3

from PIL import Image, ImageDraw
import numpy as np
import cv2
import sys

# 加载MNIST测试图像
def load_img_data(img_path):
    img = cv2.imread(img_path)
    print(f"img shape is {img.shape}")

    img_d = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
    img_d = cv2.resize(img_d, (56, 56)).astype(np.float32)
    img_d = img_d[np.newaxis,:,:,:]
    img_d = img_d - 128
    img_d = img_d.astype(np.int8)

    print(f"resize img shape is {img_d.shape}")
 
    return img_d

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
    img_test = load_img_data("example.png")
    c_file = "test_image_provider.cc"
    im2col(img_test, c_file)