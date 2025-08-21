#!/usr/bin/env make -f
#
# Project:  Senni
# File:     Makefile
#
# Copyright (C) 2025 JCA. All Rights Reserved.
#
TARGET := kernel.elf

EXTRA_CXXFLAGS = -I$(NG_ROOT)/include/boot

LDSCRIPT := linker.ld

BUILD_DATE := $(shell date "+%a %b %d %T %Z %Y")
GIT_STRING := $(shell git describe --always --dirty --tags)

DEFINES := -DNG_BUILD_DATE="\"$(BUILD_DATE)\""
DEFINES += -DNG_GIT_STRING="\"$(GIT_STRING)\""
DEFINES += -DNG_KERNEL

CXX_SRC := $(wildcard *.cpp x86_64/*.cpp)

NG_KERN_TEST ?=
ifneq ($(NG_KERN_TEST),)
	CXX_SRC += $(wildcard test/*.cpp)
	DEFINES += -DNG_KERN_TEST
endif

include $(NG_ROOT)/sources/makedefs/common.mk
