TARGET   := rotate
SRC_DIR  := src
BIN_DIR  := bin
CC       := gcc

CFLAGS   ?= -O2 -g
INPUT    ?= random
DEBUG    ?= 0
SYNTAX   ?= intel
DATA     ?= data/matrix.txt

ifeq ($(filter $(INPUT),random console file),)
$(error INPUT must be random, console or file)
endif
ifeq ($(filter $(SYNTAX),intel att),)
$(error SYNTAX must be intel or att)
endif

ifeq ($(OS),Windows_NT)
    PLATFORM := WINDOWS
    EXE      := .exe
    SHELL    := cmd.exe
    FIXPATH   = $(subst /,\,$1)
    MKDIR     = if not exist $(call FIXPATH,$1) mkdir $(call FIXPATH,$1)
    RMDIR     = if exist $(call FIXPATH,$1) rmdir /S /Q $(call FIXPATH,$1)
    RMFILES   = del /Q $(call FIXPATH,$1) 2>nul || ver >nul
else
    PLATFORM := LINUX
    EXE      :=
    FIXPATH   = $1
    MKDIR     = mkdir -p $1
    RMDIR     = rm -rf $1
    RMFILES   = rm -f $1
endif

override CFLAGS += -Wall -Wextra -DPLATFORM_$(PLATFORM) -DINPUT_$(INPUT) \
                   -DDEBUG=$(DEBUG) -DASM_SYNTAX=\"$(SYNTAX)\" -DDATA_FILE=\"$(DATA)\"

C_SRCS   := $(wildcard $(SRC_DIR)/*.c)
ASM_SRCS := $(SRC_DIR)/rotate_$(SYNTAX).S
OBJS     := $(patsubst $(SRC_DIR)/%.c,$(BIN_DIR)/%.o,$(C_SRCS)) \
            $(patsubst $(SRC_DIR)/%.S,$(BIN_DIR)/%.o,$(ASM_SRCS))
DEPS     := $(OBJS:.o=.d)
PROGRAM  := $(BIN_DIR)/$(TARGET)$(EXE)

CONFIG_FILE := $(BIN_DIR)/config.txt
CONFIG      := $(CC) $(CFLAGS)
ifeq ($(filter clean distclean,$(MAKECMDGOALS)),)
ifneq ($(CONFIG),$(file < $(CONFIG_FILE)))
$(shell $(call MKDIR,$(BIN_DIR)))
$(file > $(CONFIG_FILE),$(CONFIG))
endif
endif

.PHONY: all run clean distclean info

all: $(PROGRAM)

$(PROGRAM): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(BIN_DIR)/%.o: $(SRC_DIR)/%.c $(CONFIG_FILE) | $(BIN_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR)/%.o: $(SRC_DIR)/%.S $(CONFIG_FILE) | $(BIN_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN_DIR):
	$(call MKDIR,$@)

$(CONFIG_FILE): ;

run: $(PROGRAM)
	$(call FIXPATH,$(PROGRAM)) $(ARGS)

info:
	@echo platform=$(PLATFORM) input=$(INPUT) syntax=$(SYNTAX) debug=$(DEBUG)
	@echo sources: $(C_SRCS) $(ASM_SRCS)
	@echo objects: $(OBJS)

clean:
	$(call RMFILES,$(BIN_DIR)/*.o $(BIN_DIR)/*.d $(CONFIG_FILE))

distclean:
	$(call RMDIR,$(BIN_DIR))

include $(wildcard $(DEPS))
