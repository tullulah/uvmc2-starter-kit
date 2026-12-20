# animation_demo — a short film drawn by code and played as a recording with bezier paths.
#
#   make film                          ->  src/film.h, from tools/animate.py (it ships made)
#   make uvm2                          ->  build_uvm2/animation_demo.um2
#   make pitrex                        ->  build_pitrex/animation_demo.img   (Pi Zero 2 W)
#   make pitrex PITREX_BOARD=zero1     ->  build_pitrex1/animation_demo.img  (the first Pi Zero W)
#
# One recipe for every board: uvm2.mk has the PiTrex's rules too, which need PITREX_BM
# and PITREX_TOOLCHAIN (sdk/docs/pitrex.md). Needs uvmc2-sdk v1.5.0.
ifndef UVMC2_KIT
UVMC2_KIT   := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))../..)
endif
UVMC2_SDK   ?= $(UVMC2_KIT)/sdk
UVM2_SDK    ?= $(UVMC2_SDK)/uvm2-sdk
RP2350_SDK  ?= $(UVMC2_SDK)/rp2350-sdk
VPY_C_SDK   ?= $(UVMC2_SDK)/vpy-c
PITREX_INC  ?= $(UVMC2_SDK)/pitrex-sim/include

UVM2_NAME    = animation_demo
UVM2_SRCS    = src/main.c $(VPY_C_SDK)/vpy.c
UVM2_CC      = arm-none-eabi-gcc
UVM2_CXX     = arm-none-eabi-gcc
UVM2_OBJCOPY = arm-none-eabi-objcopy
UVM2_CFLAGS  = -mthumb -mcpu=cortex-m33 -ffreestanding -O2 -std=gnu11 \
               -ffunction-sections -fdata-sections -DVPY_RP2350 \
               -Isrc -I$(VPY_C_SDK)/include -I$(PITREX_INC) -I$(UVM2_SDK)
include $(UVM2_SDK)/uvm2.mk

# python3 with numpy: PYTHON=<the one that has it>
PYTHON ?= python3
film:
	UVMC2_SDK=$(UVMC2_SDK) $(PYTHON) tools/animate.py --sheet sheet.svg

clean:
	rm -rf build_uvm2 build_pitrex build_pitrex1
.PHONY: clean film
