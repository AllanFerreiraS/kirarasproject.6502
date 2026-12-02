#ifndef _NES_CASSETTE_H_
#define _NES_CASSETTE_H_

#include "./../../utils.h"
#include "./../../formats/ines.h"
#include "./../memory.h"

struct nes_cassette_infos {
	u8  nametable_arrangement;
	u8  battery_present;
	u8  trainer_present;
	u8  alternative_nametable_present;
	u8  submapper;
	u8  vssystem_ppu_type;
	u8  vssystem_hardware_type;
	u8  extented_console_type;
	u8  miscellaneous_roms;
	u8  default_expansion_device;
	u32 mapper;
	enum dotnes_console console;
	enum dotnes_tvsystem tvsystem;
};

struct nes_cassette_chips_size {
	u32 prg_rom_size;
	u32 chr_rom_size;
	u32 prg_ram_size;
	u32 prg_nvram_size;
	u32 chr_ram_size;
	u32 chr_nvram_size;
};

struct nes_cassette {
	struct memory prg_rom;
	struct memory chr_rom;
	struct memory prg_ram;
	struct memory prg_nvram;
	struct memory chr_ram;
	struct memory chr_nvram;
	struct nes_cassette_infos infos;
};

enum nes_cassette_errno {
	NES_CASSETTE_ERRNO_OK = 0,
	NES_CASSETTE_ERRNO_FILE_NULL,
	NES_CASSETTE_ERRNO_MALLOC_NULL,
	NES_CASSETTE_ERRNO_NOT_INES_FILE,
	NES_CASSETTE_ERRNO_PRG_ROM_SIZE_EXCEEDED,
	NES_CASSETTE_ERRNO_CHR_ROM_SIZE_EXCEEDED,
	NES_CASSETTE_ERRNO_PRG_ROM_SIZE_ZERO,
	NES_CASSETTE_ERRNO_UNKOWN_CONSOLE,
	NES_CASSETTE_ERRNO_UNKOWN_TVSYSTEM,
	NES_CASSETTE_ERRNO_STRUCT_MEMORY,
	NES_CASSETTE_ERRNO_FILE_HEADER_SIZE_MATCH
};

enum nes_cassette_errno nes_cassette_load(const char *rom, struct nes_cassette *cassette);
u0 nes_cassette_print_infos(struct nes_cassette *cassette);
u0 nes_cassette_erase(struct nes_cassette *cassette);

#endif
