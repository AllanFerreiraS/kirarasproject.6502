#----------------------------
#	   Folders
#----------------------------


#----------------------------
#	   SOURCES
#----------------------------
ROOT_PATH = ./../../..
SRC_PATH = $(ROOT_PATH)/src
TESTS_PATH = $(ROOT_PATH)/tests
THIRDPARTY_PATH = $(ROOT_PATH)/thirdparty

SRC_CORE = \
	$(SRC_PATH)/chips/cpu6502.c \
	$(SRC_PATH)/chips/memory.c \
	$(TESTS_PATH)/machines/machine_test/machine_test.c

SRC_THIRDPARTY = \
	$(THIRDPARTY_PATH)/cJson/cJSON.c

#----------------------------
#	Bin Programs
#----------------------------
CC = gcc
CINCLUDES = -I$(ROOT_PATH)
CDEFINES = -DTESTS_SINGLESTEPTESTS
CFLAGS = -Wall -Wextra -g -fsanitize=address -Iprocessor

#----------------------------
#	   Files
#----------------------------
F_CMAIN = singlesteptests

#----------------------------
#      Make Executables
#----------------------------
all: singlesteptests

singlesteptests:
	$(CC) $(CINCLUDES) $(CDEFINES) $(CFLAGS) $(F_CMAIN).c $(SRC_CORE) $(SRC_THIRDPARTY) -o ./$(F_CMAIN).bin
