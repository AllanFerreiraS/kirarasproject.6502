#ifndef _INES_H_
#define _INES_H_

#include "./../utils.h"
#include <stdio.h>

#define DOTNES_HEADER_SIZE	0x10

enum dotnes_version {
	DOTNES_VERSION_ERROR,
	DOTNES_VERSION_ARCHAIC,
	DOTNES_VERSION_INES,
	DOTNES_VERSION_2DOT0
};

enum dotnes_console {
	DOTNES_CONSOLE_NES = 0,
	DOTNES_CONSOLE_VS_SYSTEM,
	DOTNES_CONSOLE_PLAYCHOICE10,
	DOTNES_CONSOLE_EXTENDED,
	DOTNES_CONSOLE_ERROR
};

enum dotnes_tvsystem {
	DOTNES_TVSYSTEM_NTSC_RP2C02 = 0,
	DOTNES_TVSYSTEM_PAL_RP2C07,
	DOTNES_TVSYSTEM_MULTIPLE_REGIONS,
	DOTNES_TVSYSTEM_DENDY_UA6538,
	DOTNES_TVSYSTEM_ERROR
};

u0	dotnes_print_header(u8 *dotnes_header);
enum	dotnes_version dotnes_header_version(u8 *dotnes_header);
enum	dotnes_console dotnes_console_type(u8 *dotnes_header);
enum	dotnes_tvsystem dotnes_tv_system(u8 *dotnes_header);
u8	dotnes_valid_constant(u8 *dotnes_header);
u8	dotnes_prg_rom_low_size(u8 *dotnes_header);
u8	dotnes_chr_rom_low_size(u8 *dotnes_header);
u8	dotnes_prg_ram_size(u8 *dotnes_header);
u8	dotnes_nametable_arrangement(u8 *dotnes_header);
u8	dotnes_persistent_memory(u8 *dotnes_header);
u8	dotnes_trainer(u8 *dotnes_header);
u8	dotnes_alternative_nametable_layout(u8 *dotnes_header);
u8	dotnes_mapper_number_lower_nibble(u8 *dotnes_header);
u8	dotnes_mapper_number_upper_nibble(u8 *dotnes_header);
u8	dotnes2dot0_mapper_upper_nibble(u8 *dotnes_header);
u8	dotnes2dot0_submapper(u8 *dotnes_header);
u8	dotnes2dot0_prg_rom_high_size(u8 *dotnes_header);
u8	dotnes2dot0_chr_rom_high_size(u8 *dotnes_header);
u8	dotnes2dot0_chr_ram_size(u8 *dotnes_header);
u8	dotnes2dot0_prg_nvram_size(u8 *dotnes_header);
u8	dotnes2dot0_chr_nvram_size(u8 *dotnes_header);
u8	dotnes2dot0_extended_console_type(u8 *dotnes_header);
u8	dotnes2dot0_ppu_type_vs_system(u8 *dotnes_header);
u8	dotnes2dot0_hardware_type_vs_system(u8 *dotnes_header);
u8	dotnes2dot0_miscellaneous_roms(u8 *dotnes_header);
u8	dotnes2dot0_default_expansion_device(u8 *dotnes_header);
#endif
