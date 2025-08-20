TARGET = ecg_mobilenet

NUCLEI_SDK_ROOT ?= ../../../../../

SOC ?= ns_core0

CORE ?= n600fd

SRCDIRS = . models

INCDIRS = . models

REBUILD_TFLM ?= 0

# if USE_NMSIS = 1, means use NMSIS lib, else use NACC lib
USE_NMSIS:=0
ifneq ($(USE_NMSIS),1)
NACC_DEFINES := -DUSE_NACC
NACC_DEFINES += -DNACC_CONV_ALT
NACC_DEFINES += -DNACC_DEPTH_CONV_ALT
NACC_DEFINES += -DNACC_MAXPOOL_ALT
NACC_DEFINES += -DNACC_AVGPOOL_ALT
NACC_DEFINES += -DNACC_ELEMENT_ADD_ALT
NACC_DEFINES += -DNACC_ELEMENT_MUL_ALT
NACC_DEFINES += -DNACC_FULLYCONNECT_ADD_ALT
NACC_DEFINES += -DBASIC_BROADCAST_NUM=0 -DBASIC_BROADCAST_MODE=0
endif

CXXFLAGS += $(NACC_DEFINES)

CFLAGS += $(NACC_DEFINES)

SRCDIRS += $(NUCLEI_SDK_ROOT)/Components/tflm/libnacc

INCDIRS += $(NUCLEI_SDK_ROOT)/Components/tflm $(NUCLEI_SDK_ROOT)/Components/tflm/third_party/flatbuffers/include/  $(NUCLEI_SDK_ROOT)/Components/tflm/third_party/gemmlowp

ifeq ($(REBUILD_TFLM), 1)
MIDDLEWARE := tflm
CXXFLAGS += -DDEBUG_CYCLE
CFLAGS += -DDEBUG_CYCLE
#CXXFLAGS += -DDEBUG_CYCLE -DENABLE_BENCH
#CFLAGS += -DDEBUG_CYCLE -DENABLE_BENCH
else


LIBDIRS += $(NUCLEI_SDK_ROOT)/Components/tflm/libnacc
LDFLAGS += -ltensorflow-microlite_$(CORE)
ADDITIONAL_DEFINES := \
  -DNMSIS_NN \
  -DTF_LITE_USE_GLOBAL_MIN \
  -DTF_LITE_USE_GLOBAL_MAX \
  -DTF_LITE_MCU_DEBUG_LOG \
  -DTF_LITE_USE_GLOBAL_CMATH_FUNCTIONS \
  -DTF_LITE_STATIC_MEMORY \
  -DTF_LITE_DISABLE_X86_NEON \
  -DKERNELS_OPTIMIZED_FOR_SPEED \
  -D_DEFAULT_SOURCE

CC_WARNINGS := \
  -Wsign-compare \
  -Wdouble-promotion \
  -Wshadow \
  -Wunused-variable \
  -Wunused-function \
  -Wswitch \
  -Wvla \
  -Wall \
  -Wextra \
  -Wmissing-field-initializers \
  -Wstrict-aliasing \
  -Wno-unused-parameter

TFLM_COMMON_FLAGS = \
  -mexplicit-relocs \
  -fno-builtin-printf \
  -fno-exceptions \
  -fno-unwind-tables \
  -funsigned-char \
  -Wno-write-strings \
  -fno-delete-null-pointer-checks \
  -fomit-frame-pointer \
  $(ADDITIONAL_DEFINES) \
  $(CC_WARNINGS)

CXXFLAGS += $(TFLM_COMMON_FLAGS) \
  -std=gnu++17 \
  -fno-rtti \
  -fno-threadsafe-statics \
  -fno-use-cxa-atexit \
  -fpermissive

CFLAGS += $(TFLM_COMMON_FLAGS) \
       -Wno-int-conversion

LDFLAGS += \
  -lstdc++ \
  -lm
endif
NMSIS_LIB := nmsis_nn

STDCLIB ?= newlib_full

COMMON_FLAGS := -O3

include $(NUCLEI_SDK_ROOT)/Build/Makefile.base
