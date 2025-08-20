import os
import numpy as np
import matplotlib.pyplot as plt
from PIL import Image
import wfdb
from sklearn.model_selection import train_test_split
import tensorflow as tf
from tqdm import tqdm

if __name__ == "__main__":
    # -----------------------------
    # Step 1: 加载 ECG 数据
    # -----------------------------
    def load_ecg_data(base_dir, normal_label=0):
        X = []
        y = []

        for root, dirs, files in os.walk(base_dir):
            if "RECORDS" in files:
                continue
            for file in tqdm(files):
                if file.endswith(".dat"):
                    record_name = file[:-4]
                    path = os.path.join(root, record_name)
                    try:
                        record = wfdb.rdrecord(path)
                        signal = record.p_signal[:, :12]  # 取前12导联
                        label = normal_label if 'normal' in root else 1
                        X.append(signal)
                        y.append(label)
                    except Exception as e:
                        continue
        return np.array(X), np.array(y)


    print("Step 1: 加载 ECG 数据...")
    X, y = load_ecg_data("/Local/shuzhuo/tinyML/ATrain/ptb-diagnostic-ecg-database-1.0.0/", normal_label=0)  # 修改为你自己的路径
    print(f"数据形状: {X.shape}, 标签形状: {y.shape}")


    # -----------------------------
    # Step 2: 将 ECG 波形转换为图像
    # -----------------------------
    def ecg_to_image(signal, size=(224, 224)):
        plt.figure(figsize=(2.24, 2.24), dpi=100)
        for i in range(signal.shape[1]):
            plt.plot(signal[:, i], color='black', linewidth=0.5)
        plt.axis('off')
        plt.tight_layout()
        plt.savefig("temp.png", bbox_inches='tight', pad_inches=0)
        plt.close()

        img = Image.open("temp.png").convert("RGB")
        img = img.resize(size)
        return np.array(img) / 255.0


    print("Step 2: 将 ECG 转换为图像...")
    X_images = np.array([ecg_to_image(x) for x in X])
    print(f"图像数据形状: {X_images.shape}")


    # -----------------------------
    # Step 3: 划分数据集
    # -----------------------------
    print("Step 3: 划分数据集...")
    X_train, X_val, y_train, y_val = train_test_split(X_images, y, test_size=0.2, random_state=42)   

    # -----------------------------
    # Step 10: 可选 - 评估 TFLite 模型
    # -----------------------------
    print("评估 TFLite 模型...")
    tflite_quantized_model = "../pretrained_models/ecg_mobilenet_int8.tflite"
    interpreter = tf.lite.Interpreter(model_path=tflite_quantized_model)
    interpreter.allocate_tensors()
    input_details = interpreter.get_input_details()
    output_details = interpreter.get_output_details()

    correct = 0
    for i in range(len(X_val)):
        input_data = (X_val[i] * 255).astype(input_details[0]['dtype'])
        input_data = np.expand_dims(input_data, axis=0)
        interpreter.set_tensor(input_details[0]['index'], input_data)
        interpreter.invoke()
        output_data = interpreter.get_tensor(output_details[0]['index'])
        pred = 1 if output_data[0][0] > 0.5 else 0
        if pred == y_val[i]:
            correct += 1

    acc = correct / len(X_val)
    print(f"TFLite INT8 模型准确率: {acc:.4f}")
    
    # 取一个测试数据
    input_data = (X_val[0] * 255).astype(input_details[0]['dtype'])
    input_data = np.expand_dims(input_data, axis=0)
    def im2array(data, c_file):
        test = list(data.flatten())
        with open (c_file, 'w') as f:
            header_line = "unsigned char imgArray[" + str(len(test)) + "]" + " {\n"
            f.write(header_line)

            for i in range(0, len(test), 12):
                chunk = test[i:i+12]
                line = ", ".join([str(hex(x)) for x in chunk])
                line += ","
                f.write(f"    {line}\n")

            f.write("};\n")
    c_file = "test_image_provider.cc"
    im2array(input_data, c_file)


