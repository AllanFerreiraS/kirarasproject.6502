
#----------------------------
#	   Folders
#----------------------------
BUILD_DIR = ./build
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

#----------------------------
#	   SOURCES
#----------------------------
ROOT_PATH = ./../../..
SRC_PATH = $(ROOT_PATH)/src
FRONTEND_PATH = $(ROOT_PATH)/frontend

SRC_CORE = \
	$(SRC_PATH)/chips/cpu6502.c \
	$(SRC_PATH)/chips/memory.c

SRC_FRONTEND = \
	$(FRONTEND_PATH)/disassemble/disassemble.c

#----------------------------
#	   Files
#----------------------------
F_C_MAIN = disasm_test
F_ASM = disasm

#----------------------------
#	Bin Programs
#----------------------------
CC = gcc
CINCLUDES = -I$(ROOT_PATH)
# C_DEFINES
CFLAGS = -Wall -Wextra -g -fsanitize=address -Iprocessor
CA65 = ca65
LD65 = ld65

#----------------------------
#      Make Executables
#----------------------------
all: disasm_test disasm_rom

disasm_test: $(BUILD_DIR)
	$(CC) $(CINCLUDES) $(CFLAGS) $(F_C_MAIN).c $(SRC_CORE) $(SRC_FRONTEND) -o $(BUILD_DIR)/$(F_C_MAIN).bin

disasm_rom: $(BUILD_DIR)
	$(CA65) -l $(F_ASM).lst $(F_ASM).ca65
	$(LD65) $(F_ASM).o -o $(BUILD_DIR)/$(F_ASM).bin -C $(F_ASM).cfg
	rm ./*.o
clean:
	rm -r $(BUILD_DIR)/*
