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

    x_test = cv2.resize(x_test, (224, 224)).astype(np.float32)
    x_test = x_test.astype(np.uint8)
    # TensorFlow Lite期望输入形状为[N, 224, 224, 3]
    x_test = np.expand_dims(x_test, axis=0)

    print(f"x_test.shape is {x_test.shape}")
 
    return x_test

# 测试模型的准确度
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
    print(output.shape)

    # 创建类别ID和概率的元组列表
    class_idx_and_prob = list(enumerate(output[0, :]))
    # print(class_idx_and_prob)

    # 根据概率值降序排列
    sorted_class_idx_and_prob = sorted(class_idx_and_prob, key=lambda x: x[1], reverse=True)
    # print(sorted_class_idx_and_prob)
    # 加载ImageNet标签
    with open('imagenet1000_clsidx_to_labels.json', 'r') as f:
        classes = json.load(f)

    # 打印top 3预测结果及其对应的标签
    for i in range(3):
        idx, prob = sorted_class_idx_and_prob[i]
        print(idx, prob)
        print(f"Label: {classes[str(idx)]}, Probability: {prob}")


if __name__ == "__main__":
    model_path = "../pretrained_models/resnet50_v2_224_int8.tflite"
    x_test = load_img_data("ILSVRC2012_val_00026100.JPEG")
    evaluate_tflite_model(model_path, x_test)

