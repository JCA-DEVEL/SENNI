#!/usr/bin/env make -f
#
# Project:  Senni
# File:     common.mk
#
# Copyright (C) 2025 JCA. All Rights Reserved.
#
-include $(NG_ROOT)/sources/makedefs/config.mk

EXTRA_CXXFLAGS ?=
EXTRA_LDFLAGS ?=
DEFINES ?=
SUBDIRS ?=
SUBDIR_DEPS ?=
TARGET ?=
LDSCRIPT ?=

CXX_SRC ?= $(wildcard *.cpp)
CXX_OBJ ?= $(CXX_SRC:.cpp=.o)
DEP ?= $(CXX_OBJ:.o=.d)

ASM_SRC ?= $(wildcard *.S)
ASM_OBJ := $(ASM_SRC:.S=.o)

OBJ := $(CXX_OBJ) $(ASM_OBJ)

ASFLAGS := -f elf64 -g -F dwarf

CXXFLAGS := --target=x86_64-unknown-none \
			-ffreestanding \
			-nostdlib \
			-march=x86-64 \
			-mtune=generic \
			-Wall \
			-Wextra \
			-Wuninitialized \
			-MMD -MP \
			-fno-exceptions \
			-fno-rtti \
			-fno-unwind-tables \
			-fno-asynchronous-unwind-tables \
			-fno-use-cxa-atexit \
			-mno-stack-arg-probe \
			-mgeneral-regs-only \
			-fstack-protector-all \
			-fno-lto \
			-fno-PIC \
			-m64 \
			-mabi=sysv \
			-mno-80387 \
			-mno-mmx \
			-mno-sse \
			-mno-sse2 \
			-mno-red-zone \
			-ffast-math \
			-mcmodel=large \
			-std=c++23 \
			-I$(NG_ROOT)/include \
			$(EXTRA_CXXFLAGS)

LDARGS := $(EXTRA_LDFLAGS) \
		  -o $(TARGET) \
		  $(OBJ)

ifneq ($(LDSCRIPT),)
LDARGS += -T $(LDSCRIPT)
endif

ifeq ($(NG_BUILD_TYPE),debug)
CXXFLAGS += -g \
            -O3
else
CXXFLAGS += -O3
LDARGS += --strip-all
endif

ifneq ($(TARGET),)
COMPILE_COMMANDS := compile_commands.json
else
COMPILE_COMMANDS :=
endif

DEFINES += -DNG_BUILD_TYPE="\"$(NG_BUILD_TYPE)\""
ifeq ($(NG_BUILD_TYPE),release)
DEFINES += -DNG_RELEASE_BUILD
else
DEFINES += -DNG_DEBUG_BUILD
endif

.PHONY: all
all: $(TARGET) $(SUBDIRS) $(COMPILE_COMMANDS)

.PHONY: $(SUBDIRS)
$(SUBDIRS):
	$(MAKE) -C $@

define gen_subdir_deps
$(foreach dep,$(SUBDIR_DEPS),\
  $(eval $(firstword $(subst :, ,$(dep))): $(word 2,$(subst :, ,$(dep))))\
)
endef

$(eval $(call gen_subdir_deps))

$(TARGET): $(OBJ) $(LDSCRIPT)
	$(LD) $(LDARGS)

%.o %.o.json: %.cpp
	$(CXX) $(CXXFLAGS) $(DEFINES) -MJ $*.o.json -c $< -o $*.o

%.o: %.S
	$(AS) $(ASFLAGS) $< -o $@

$(COMPILE_COMMANDS): $(CXX_OBJ:=.json)
	$(NG_ROOT)/sources/tools/compile-commands $^ > $@

.PHONY: clean
clean:
	rm -rf $(TARGET) $(OBJ) $(CXX_OBJ:=.json) $(DEP) $(COMPILE_COMMANDS)
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done

-include $(DEP)
