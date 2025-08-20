#!/bin/env python3

import numpy as np
import cv2
import tensorflow as tf
import sys
# from PIL import Image

def xywh2xyxy(x):
    y = np.zeros(x.shape, dtype=np.float32)
    y[..., 0] = x[..., 0] - x[..., 2] / 2
    y[..., 1] = x[..., 1] - x[..., 3] / 2
    y[..., 2] = x[..., 0] + x[..., 2] / 2
    y[..., 3] = x[..., 1] + x[..., 3] / 2
    return y

def non_max_suppression(prediction, conf_thres=0.7):
    x = prediction[prediction[..., 4] > conf_thres]
    if not x.shape[0]:
        return []
    box = xywh2xyxy(x[:, :4])
    print([a for a in prediction[..., 4] if a > conf_thres])
    return box

def sigmoid(x):
    return 1 / (1 + np.exp(-x)) 

if __name__ == "__main__":
    model_path = "../pretrained_models/yoloface_int8.tflite"
    img_path = "example.png"

    img = cv2.imread(img_path)
    img_d = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)
    H, W, _ = img.shape

    w_scale = W / 56.
    h_scale = H / 56.

    img_d = cv2.resize(img_d, (56, 56)).astype(np.float32)
    img_d = img_d[np.newaxis,:,:,:]
    img_d = img_d - 128
    img_d = img_d.astype(np.int8)

    interpreter = tf.lite.Interpreter(model_path=model_path)
    interpreter.allocate_tensors()

    input_details = interpreter.get_input_details()
    output_details = interpreter.get_output_details()

    np.set_printoptions(threshold=sys.maxsize)

    interpreter.set_tensor(input_details[0]['index'], img_d)
    interpreter.invoke()
    output_data = interpreter.get_tensor(output_details[0]['index'])

    output = output_data[0].astype(np.float32)

    output = (output+15)*0.14218327403068542
    #print(output.shape)

    nx,ny,_ = output.shape

    anchors = np.zeros([3, 1, 1, 2], dtype=np.float32)
    anchors[0,0,0,:] = [9, 14]
    anchors[1,0,0,:] = [12, 17]
    anchors[2,0,0,:] = [22, 21]
    output = output.reshape((7,7,3,6)).transpose([2,0,1,3])

    yv, xv = np.meshgrid(np.arange(ny), np.arange(nx))

    grid = np.stack((yv, xv), 2).reshape((1, ny, nx, 2)).astype(np.float32)

    output[..., 0:2] = (sigmoid(output[..., 0:2]) + grid) * 8
    output[..., 2:4] = np.exp(output[..., 2:4]) * anchors
    output[..., 4:] = sigmoid(output[..., 4:])

    output = output.reshape((-1, 6))

    boxes = non_max_suppression(output, 0.7)

    if len(boxes) != 0:
        for detect in boxes:
            detect[[0,2]] *= w_scale
            detect[[1,3]] *= h_scale
            detect = detect.astype(np.int32)
            print(detect)
            cv2.rectangle(img, (detect[0], detect[1]), (detect[2], detect[3]), (0,0,255), 2)
    print("Show in result.jpg")
    cv2.imwrite("result.jpg", img)
    #cv2.imshow('img', img)
    #cv2.waitKey(0)
