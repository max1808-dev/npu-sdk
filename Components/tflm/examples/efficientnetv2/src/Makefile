TARGET = efficientnet_v2

NUCLEI_SDK_ROOT ?= ../../../../../

# set REBUILD_TFLM = 0 means use tflm static library, now just support n300fd and nx900fd.a
# set REBUILD_TFLM = 1 means compile tflm by source which will cost a lot of time
REBUILD_TFLM ?= 1

# if USE_NACC_ALT = 1, means use NACC accelerate, else use CPU
USE_NACC_ALT ?= 0
SOC ?= ns_core0
CORE ?= n300fd

ARCH_EXT ?= 

DOWNLOAD ?= ddr

SRCDIRS = .

INCDIRS = .

NMSIS_LIB := nmsis_nn

STDCLIB ?= newlib_small

COMMON_FLAGS := -O3 -DDEBUG_CYCLE

include $(NUCLEI_SDK_ROOT)/Components/tflm/examples/Makefile.common
