# ST MNIST v1

## Run with NXNN on EvalSoC QEMU

From the SDK root, with the Nuclei toolchain and NXNN-enabled QEMU available:

```sh
make -C Components/tflm/examples/mnist/src SIMU=qemu NXNN_VERIFY=1
qemu-system-riscv64 -M nuclei_evalsoc,download=ilm -cpu nuclei-nx900fd \
  -nographic -bios none -kernel Components/tflm/examples/mnist/src/mnist.elf
```

With `USE_NXNN=1`, the standard TFLM INT8 Conv2D execution path tries
`libnxnn` before running the CPU kernel. The three INT8 Conv2D nodes use NXNN with fused ReLU
through the TFLM activation bounds. The remaining nodes run on the CPU.
`NXNN_VERIFY=1`
checks each NXNN Conv2D output byte against TFLM's integer reference.
`USE_NXNN=0` selects the existing backend configuration.
Clean the build before changing backend or verification options.

The QEMU model expects paired little-endian INT32 arrays for QM (Q31
multiplier) and QS (signed shift), one entry per output channel, and uses
TFLM's double-rounding rule.

The SDK programs tensor DMA enables together in `RELOAD` (register ID
`0x0003`) and uses each tensor's `SRAM_CTRL` for its SRAM offset.
On `start`, NXNN automatically reloads enabled input tensors into its
internal SRAM. The QEMU model currently stages inputs per operation.
Tensor lengths are byte counts in bits `[23:0]`, with bits `[31:24]` zero.

The SDK polls `STATUS[0]` (BUSY) before configuring a convolution and again
after submitting it. A zero `start` return means the submission was accepted.
The QEMU model keeps BUSY set until deferred execution and output writeback
finish. The current register interface defines no post-submission error bit.

## NXNN MNIST release assets

For the N300F target, pass `CORE=n300f` with `USE_NXNN=1`. The MNIST build
selects `ilp32f`, the N300F SoC extensions, and the compatible bundled
NMSIS-NN archive. From the SDK root:

```sh
n300f_opts=(PROGRAM=Components/tflm/examples/mnist/src CORE=n300f USE_NXNN=1 SIMU=qemu)
make "${n300f_opts[@]}" clean
make "${n300f_opts[@]}" dasm
make "${n300f_opts[@]}" QEMU=/path/to/qemu-system-riscv32 run_qemu
```

The N300F NXNN profile defaults to `EVALSOC_NO_UART=1`. Startup and console
output skip UART accesses. The SDK's `run_qemu` target loads
`SoC/evalsoc/qemu-no-uart.json` to disable the QEMU UART0 device and set
the CPU IRegion base to `0xe0000000`. For a
direct QEMU invocation, add `soc-cfg=/path/to/qemu-no-uart.json` to the
`-M nuclei_evalsoc,download=ilm` options. The QEMU test register still
reports simulation exit. Use a clean build with `EVALSOC_NO_UART=0` only
for a board with UART.

The N300F profile also defaults to `MNIST_RTL_DEBUG=1`. MNIST writes
`0x5a5a0001` and `0x5a5a0002` to `0x70080000` immediately before and
after `BENCH_INIT()`. The SDK's `run_qemu` target passes `mnist-debug=on`.
Before invoking each operator, TFLM writes `0x5a5aee16` to `0x70080000`,
its one-based operator index to `0x7008000c`, then writes `1` followed by
`0` to `0x70080004`.
After each successful operator invocation and temporary-allocation cleanup,
TFLM writes `1` followed by `0` to `0x70080008`.
MNIST writes `0x5a5a0005` and `0x5a5a0006` to `0x70080000` before and
after `BENCH_END()`. For each of the 36 scores it writes `0x5a5a0007` to
`0x70080000`, then writes the score multiplied by 1000 and truncated to
an integer at `0x70080010 + 4 * i`.
For a direct QEMU invocation, include this machine option and use
`-trace enable=memory_region_ops_write -D mnist-debug.log`.

From the SDK root, use a clean Nuclei GNU build for EvalSoC N300FD
(`CORE=n300fd`, RV32) to generate all six release assets from the same ELF:

```sh
opts=(PROGRAM=Components/tflm/examples/mnist/src TOOLCHAIN=nuclei_gnu
      SOC=evalsoc CORE=n300fd DOWNLOAD=ilm USE_NXNN=1 NXNN_VERIFY=0 SIMU=qemu)
make "${opts[@]}" clean
make "${opts[@]}" dasm
```

Attach `mnist.elf`, `mnist.dump`, `mnist.dasm`, `mnist.hex`,
`mnist.srec`, and `mnist.verilog` from
`Components/tflm/examples/mnist/src` to each NXNN MNIST GitHub Release.
Record the changes, the compatible QEMU commit, and the tested run command.
For N300FD, use `qemu-system-riscv32` with `-cpu nuclei-n300fd`.

## **Use case** : `Image classification`

# Model description


This folder contains a custom model ST-MNIST for MNIST type datasets. ST-MNIST model is a depthwise separable convolutional based model architecture and can be used for different MNIST use-cases, e.g. alphabet recognition, digit recognition, or fashion MNIST etc.


ST-MNIST model accepts an input shape of 28 x 28, which is standard for MNIST type datasets.  The pretrained model is also quantized in int8 using tensorflow lite converter.

## Network information


| Network Information     |  Value          |
|-------------------------|-----------------|
|  Framework              | TensorFlow Lite |
|  Quantization           | int8            |


## Network inputs / outputs


For an image resolution of 28x28 and 36 classes : 10 integers (from 0-9) and 26 alphabets (upper-case A-Z)

| Input Shape | Description |
| ----- | ----------- |
| (1, 28, 28, 1) | Single 28x28 grey-scale image with UINT8 values between 0 and 255 |

| Output Shape | Description |
| ----- | ----------- |
| (1, 36) | Per-class confidence for 36 classes in FLOAT32|


## Recommended Platforms


| Platform | Supported | Recommended |
|----------|-----------|-----------|
| STM32L0  |[]|[]|
| STM32L4  |[x]|[x]|
| STM32U5  |[x]|[x]|
| STM32H7  |[x]|[x]|
| STM32MP1 |[x]|[]|
| STM32MP2 |[x]|[]|
| STM32N6  |[x]|[]|


# Performances

## Metrics

- Measures are done with default STM32Cube.AI configuration with enabled input / output allocated option.
- `tfs` stands for "training from scratch", meaning that the model weights were randomly initialized before training.


### Reference **MCU** memory footprint based on EMNIST-Byclass dataset (see Accuracy for details on dataset)


| Model             | Format | Resolution | Series  | Activation RAM | Runtime RAM | Weights Flash | Code Flash | Total RAM   | Total Flash | STM32Cube.AI version  |
|-------------------|--------|------------|---------|----------------|-------------|---------------|------------|-------------|-------------|-----------------------|
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8   | 28x28x1    | STM32H7 | 17.21 KiB     | 4.49 KiB       | 10.08 KiB    | 46.8 KiB    | 21.7 KiB   | 56.88 KiB  | 10.0.0                 |


### Reference **MCU** inference time based on EMNIST-Byclass dataset (see Accuracy for details on dataset)


| Model             | Format | Resolution | Board            |   Frequency   | Inference time (ms) | STM32Cube.AI version  |
|-------------------|--------|------------|------------------|---------------|---------------------|-----------------------|
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8   | 28x28x1    | STM32H747I-DISCO | 400 MHz       |      3.41 ms       | 10.0.0                 |


### Reference **MPU** inference time based on EMNIST-Byclass dataset (see Accuracy for details on dataset)
| Model                                                                                                                           |  Format  | Resolution | Quantization  | Board             | Execution Engine | Frequency | Inference time (ms) | %NPU  | %GPU  | %CPU | X-LINUX-AI version |       Framework       |
|---------------------------------------------------------------------------------------------------------------------------------|----------|------------|---------------|-------------------|------------------|-----------|---------------------|-------|-------|------|--------------------|-----------------------|
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8     | 28x28x1    |  per-channel**  | STM32MP257F-DK2   | 2 CPU            | 1500  MHz | 0.31  ms            | 0     | 0     | 100    | v5.1.0           | TensorFlowLite 2.11.0 |
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8     | 28x28x1    |  per-channel  | STM32MP157F-DK2   | 2 CPU            | 800  MHz  | 0.69 ms             | NA    | NA    | 100  | v5.1.0             | TensorFlowLite 2.11.0 |
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8     | 28x28x1    |  per-channel  | STM32MP135F-DK2   | 1 CPU            | 1000 MHz  | 1.070 ms            | NA    | NA    | 100  | v5.1.0             | TensorFlowLite 2.11.0 |

** **To get the most out of MP25 NPU hardware acceleration, please use per-tensor quantization**

### Accuracy with EMNIST-Byclass dataset


Dataset details: [link](https://www.nist.gov/itl/products-and-services/emnist-dataset) , by_class, digits from [0-9] and capital letters [A-Z]. Number of classes: 36, Number of train images: 533,993, Number of test images: 89,264.

| Model | Format | Resolution | Top 1 Accuracy |
|-------|--------|------------|----------------|
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs.h5) | Float | 28x28x1     | 91.89 % |
| [ST MNIST Byclass v1 tfs](./ST_pretrainedmodel_public_dataset/emnist_byclass/st_mnist_v1_28_tfs/st_mnist_v1_28_tfs_int8.tflite) | Int8 | 28x28x1    | 91.47 % |

Following we provide the confusion matrix for the model with Float32 weights.

![plot](./doc/img/st_emnist_by_class_confusion_matrix.png)

Following we provide the confusion matrix for the quantized model with INT8 weights.

![plot](./doc/img/st_emnist_by_class_confusion_matrix_int8.png)


## Retraining and Integration in a simple example:

Please refer to the stm32ai-modelzoo-services GitHub [here](https://github.com/STMicroelectronics/stm32ai-modelzoo-services)


# References


<a id="1">[1]</a>
"EMNIST : NIST Special Dataset," [Online]. Available: https://www.nist.gov/itl/products-and-services/emnist-dataset.

<a id="2">[2]</a>
"EMNIST: an extension of MNIST to handwritten letters". https://arxiv.org/abs/1702.05373

## Compare NXNN convolution output with the scalar reference

From the SDK root, clean and build the N300F MNIST debug firmware.

```bash
app=Components/tflm/examples/mnist/src
opts=(CORE=n300f USE_NXNN=1 NXNN_VERIFY=0 MNIST_RTL_DEBUG=1
      EVALSOC_NO_UART=1 SIMU=qemu MNIST_NXNN_DUMP=1)
make -C "$app" "${opts[@]}" clean
make -C "$app" -j8 "${opts[@]}" dasm
```

Use the same ELF for QEMU and RTL. The ILM linker script reserves
`0x70070000–0x7007ffff` in DLM. Each record contains the convolution
configuration, BADDRs, and the IFM, WGT, Bias, QM and QS snapshots. TFLM's
scalar INT8 reference runs on the live inputs before submission. The firmware
saves the NXNN OFM after STATUS.BUSY clears and records the comparison
result. A mismatch is recorded and inference continues with the NXNN OFM.
The three MNIST records correspond to one-based operator indices 2, 4 and 6.
A pending record can be inspected if the target stays busy.

Export the full reserved region once inference stops, for example at
`simulation_exit` in the QEMU build. The GDB end address is exclusive.

```gdb
dump binary memory qemu-dlm.bin 0x70070000 0x70080000
```

Export the same range from RTL as a raw binary in ascending byte-address
order, then compare. The script reports the first unequal byte per tensor
and prints output coordinates for OFM differences.

```bash
python3 Components/tflm/examples/mnist/script/check_nxnn_dump.py qemu-dlm.bin
python3 Components/tflm/examples/mnist/script/check_nxnn_dump.py rtl-dlm.bin --baseline qemu-dlm.bin
```

The same build captures every TFLM operator, including CPU operators, in a
separate DLM region at `0x70050000–0x7006ffff`. Each operator has an input
record before invocation and an output record immediately after invocation.
Records include the subgraph, one-based operator number, builtin code, invoke
status and each tensor's index, element type, shape and raw bytes. An operator
that fails records its status without copying its output. The NXNN region
above still holds the scalar comparison and NPU-specific configuration.

```gdb
dump binary memory qemu-ops.bin 0x70050000 0x70070000
```

```bash
python3 Components/tflm/examples/mnist/script/check_mnist_op_dump.py qemu-ops.bin
python3 Components/tflm/examples/mnist/script/check_mnist_op_dump.py rtl-ops.bin --baseline qemu-ops.bin
```
