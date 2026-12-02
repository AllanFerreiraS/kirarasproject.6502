#----------------------------
#	   Folders
#----------------------------
D_BUILD = ./build
D_LINKERS = ./linkers
D_ROMS = ./roms
MKDIRS = $(D_BUILD) $(D_LINKERS) $(D_ROMS)

$(MKDIRS):
	mkdir -p $@

#----------------------------
#	   SOURCES
#----------------------------
ROOT_PATH = ./../../..
SRC_PATH = $(ROOT_PATH)/src
TESTS_PATH = $(ROOT_PATH)/tests
FRONTEND_PATH = $(ROOT_PATH)/frontend

SRC_CORE = \
	$(SRC_PATH)/chips/cpu6502.c \
	$(SRC_PATH)/chips/memory.c \
	$(TESTS_PATH)/machines/machine_test/machine_test.c

SRC_FRONTEND = \
	$(FRONTEND_PATH)/terminal_ui/terminal_ui.c \
	$(FRONTEND_PATH)/debugger/debugger.c \
	$(FRONTEND_PATH)/disassemble/disassemble.c

#----------------------------
#	   Files
#----------------------------
F_C_MAIN = debugger_test
F_ROM_1 = rom_1

#----------------------------
#	Bin Programs
#----------------------------
CC = gcc
CINCLUDES = -I$(ROOT_PATH)
C_DEFINES = -DFRONTEND_DEBUGGER
CFLAGS = -Wall -Wextra -g -fsanitize=address -Iprocessor
CA65 = ca65
LD65 = ld65


#----------------------------
#      Make Executables
#----------------------------
all: debugger_test rom_1

debugger_test: $(MKDIRS)
	$(CC) $(CINCLUDES) $(C_DEFINES) $(CFLAGS) $(F_C_MAIN).c $(SRC_CORE) $(SRC_FRONTEND) -o $(D_BUILD)/$(F_C_MAIN).bin

rom_1: $(MKDIRS)
	$(CA65) -l $(D_ROMS)/$(F_ROM_1).lst $(D_ROMS)/$(F_ROM_1).ca65
	$(LD65) $(D_ROMS)/$(F_ROM_1).o -o $(D_BUILD)/$(F_ROM_1).bin -C $(D_LINKERS)/$(F_ROM_1).cfg
	rm $(D_ROMS)/*.o

clean:
	rm -r $(D_BUILD)/*
