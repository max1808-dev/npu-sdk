#!/bin/env python3

import cv2
import numpy as np
import tensorflow as tf
from tensorflow.keras.datasets import mnist
import json

def load_img_data(img):
    img = cv2.imread(img)
    x_test = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
    H, W, _ = img.shape
    print("img.shape is (%d %d)" % (H, W))

    x_test = cv2.resize(x_test, (128, 128)).astype(np.float32)
    x_test = x_test.astype(np.uint8)
    # TensorFlow Lite期望输入形状为[N, 128, 128, 3]
    x_test = np.expand_dims(x_test, axis=0)

    print(f"x_test.shape is {x_test.shape}")
 
    return x_test

class_names = [ "daisy", "dandelion", "roses", "sunflowers", "tulips" ]
def evaluate_tflite_model(model_path, x_test):
    # 加载TFLite模型
    interpreter = tf.lite.Interpreter(model_path=model_path)
    interpreter.allocate_tensors()

    # 获取输入输出张量的信息
    input_details = interpreter.get_input_details()[0]
    output_details = interpreter.get_output_details()[0]
    #print(x_test)
    # 设置输入
    interpreter.set_tensor(input_details['index'], x_test)

    # 运行推理
    interpreter.invoke()

    # 获取输出结果
    output = interpreter.get_tensor(output_details['index'])

    output = output[0, :]

    idx = np.argmax(output)

    print(f"The result is: {class_names[idx]} Probability:{output[idx]}")
    


if __name__ == "__main__":
    model_path = "../pretrained_models/st_efficientnet_lc_v1_128_tfs_int8.tflite"
    x_test = load_img_data("568715474_bdb64ccc32.jpg")
    evaluate_tflite_model(model_path, x_test)

