TARGET = mnist

NUCLEI_SDK_ROOT ?= ../../../../../

# set REBUILD_TFLM = 0 means use tflm static library, now just support n300fd and nx900fd.a
# set REBUILD_TFLM = 1 means compile tflm by source which will cost a lot of time
USE_NXNN ?= 1
ifeq ($(USE_NXNN),1)
SOC ?= evalsoc
CORE ?= nx900fd
DOWNLOAD ?= ilm
ifeq ($(CORE),n300f)
# NXNN N300F profile: single-precision ABI and SoC ISA extensions.
ARCH_EXT ?= _zicond_zba_zbb_zbc_zbs_zca_zcb_zcf_zcmp_zcmt_xxlcz
RISCV_ARCH ?= rv32imaf$(ARCH_EXT)
RISCV_ABI ?= ilp32f
# Use the bundled compatible archive regardless of application extensions.
NMSIS_LIB_ARCH ?= rv32imafc
EVALSOC_NO_UART ?= 1
MNIST_RTL_DEBUG ?= 1
endif
endif
REBUILD_TFLM ?= 0

# if USE_NACC_ALT = 1, means use NACC accelerate, else use NMSIS(CPU)
USE_NACC_ALT ?= 1
SOC ?= ns_core0
CORE ?= n300fd

ARCH_EXT ?= 

DOWNLOAD ?= ddr

SRCDIRS = .

INCDIRS = .

NMSIS_LIB := nmsis_nn

STDCLIB ?= newlib_small

COMMON_FLAGS := -O3
ifeq ($(MNIST_RTL_DEBUG),1)
COMMON_FLAGS += -DMNIST_RTL_DEBUG
QEMU_MC_EXTOPT ?= mnist-debug=on
endif
ifeq ($(EVALSOC_NO_UART),1)
COMMON_FLAGS += -DEVALSOC_NO_UART
QEMU_SOCCFG ?= qemu-no-uart.json
endif

ifeq ($(MNIST_NXNN_DUMP),1)
ifneq ($(USE_NXNN):$(SOC):$(DOWNLOAD),1:evalsoc:ilm)
$(error MNIST_NXNN_DUMP=1 requires USE_NXNN=1 SOC=evalsoc DOWNLOAD=ilm)
endif
CXXFLAGS += -DMNIST_NXNN_DUMP
endif

include $(NUCLEI_SDK_ROOT)/Components/tflm/examples/Makefile.common
