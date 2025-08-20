import os
import numpy as np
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
                        signal = record.p_signal[:, :12]  # 使用前12个导联
                        label = normal_label if 'normal' in root else 1
                        X.append(signal)
                        y.append(label)
                    except Exception as e:
                        continue
        return np.array(X), np.array(y)


    print("Step 1: 加载 ECG 数据...")
    data_dir = "/Local/shuzhuo/tinyML/ATrain/ptb-diagnostic-ecg-database-1.0.0"  # 修改为你自己的路径
    X, y = load_ecg_data(data_dir)
    print(f"数据形状: {X.shape}, 标签形状: {y.shape}")


    # -----------------------------
    # Step 2: 数据预处理（对齐长度 + 归一化）
    # -----------------------------
    def pad_or_truncate(signal, max_len=5000):
        if len(signal) > max_len:
            return signal[:max_len]
        elif len(signal) < max_len:
            pad_width = ((0, max_len - len(signal)), (0, 0))
            return np.pad(signal, pad_width, mode='constant')
        else:
            return signal

    print("Step 2: 数据预处理（对齐长度 + 归一化）...")
    X = np.array([pad_or_truncate(x) for x in X])
    X = (X - np.mean(X, axis=(0, 1))) / (np.std(X, axis=(0, 1)) + 1e-8)  # Z-score 归一化
    print(f"预处理后数据形状: {X.shape}")


    # -----------------------------
    # Step 3: 划分训练集/验证集
    # -----------------------------
    print("Step 3: 划分训练集/验证集...")
    X_train, X_val, y_train, y_val = train_test_split(X, y, test_size=0.2, random_state=42)
    print(f"训练集: {X_train.shape}, 验证集: {X_val.shape}")

    # -----------------------------
    # Step 10: 可选 - 评估 TFLite 模型
    # -----------------------------
    print("评估 TFLite 模型...")
    tflite_quantized_model = "../pretrained_models/ecg_lstm_int8.tflite"
    interpreter = tf.lite.Interpreter(model_path=tflite_quantized_model)
    interpreter.allocate_tensors()
    input_details = interpreter.get_input_details()
    output_details = interpreter.get_output_details()

    correct = 0
    for i in range(len(X_val)):
        input_data = X_val[i:i+1].astype(input_details[0]['dtype'])
        interpreter.set_tensor(input_details[0]['index'], input_data)
        interpreter.invoke()
        output_data = interpreter.get_tensor(output_details[0]['index'])
        pred = 1 if output_data[0][0] > 0.5 else 0
        if pred == y_val[i]:
            correct += 1

    acc_tflite = correct / len(X_val)
    print(f"TFLite INT8 模型准确率: {acc_tflite:.4f}")
    
     # 取一个测试数据
    input_data = X_val[0].astype(input_details[0]['dtype'])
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