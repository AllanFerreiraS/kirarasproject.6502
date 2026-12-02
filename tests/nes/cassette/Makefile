#----------------------------
#	   Folders
#----------------------------

#----------------------------
#	   SOURCES
#----------------------------
ROOT_PATH = ./../../..
SRC_PATH = $(ROOT_PATH)/src
FRONTEND_PATH = $(ROOT_PATH)/frontend

SRC_CORE = \
	$(SRC_PATH)/chips/memory.c \
	$(SRC_PATH)/formats/ines.c \
	$(SRC_PATH)/chips/nes/nes_cassette.c

#----------------------------
#	   Files
#----------------------------
F_C_MAIN = test

#----------------------------
#	Bin Programs
#----------------------------
CC = gcc
CINCLUDES = -I$(ROOT_PATH)
#C_DEFINES
CFLAGS = -Wall -Wextra -g -fsanitize=address -Iprocessor


#----------------------------
#      Make Executables
#----------------------------
all: build

build: $(MKDIRS)
	$(CC) $(CINCLUDES) $(CFLAGS) $(F_C_MAIN).c $(SRC_CORE) -o $(F_C_MAIN).bin
