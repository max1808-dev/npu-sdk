# 使用脚本转换得到数组，然后填到image_provider.cc中

from PIL import Image, ImageDraw
import numpy as np
import numpy as np
import cv2
import sys

# 创建一个随机的HWC格式的numpy数组作为示例
img = cv2.imread('test2.jpg')
img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
print(img.shape)

np.set_printoptions(threshold=sys.maxsize)
input1 = list(img.flatten())
print(type(input1))
input2 = ",".join(str(i) for i in input1)
# print(input2)
with open ("img_table.c.txt", 'w') as f:
    f.write(input2)
