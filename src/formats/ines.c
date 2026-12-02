#include "./../../include/formats/ines.h"


u0 dotnes_print_header(u8 *dotnes_header)
{
	for (u8 i = 0; i < 16; i++)
		printf("%02x ", dotnes_header[i]);
}


enum dotnes_version dotnes_header_version(u8 *dotnes_header)
{
	if (! dotnes_valid_constant(dotnes_header))
		return DOTNES_VERSION_ERROR;

	if ((dotnes_header[7] != 0x00) && ((dotnes_header[7] & 0x0C) == 0x08))
		return DOTNES_VERSION_2DOT0;
	else if ((dotnes_header[7] != 0x00) && ((dotnes_header[7] & 0x0C) == 0x04))
		return DOTNES_VERSION_ARCHAIC;
	else if ((dotnes_header[7] != 0x00) && ((dotnes_header[7] & 0x0C) == 0x00) && (dotnes_header[12] == 0x00) && (dotnes_header[13] == 0x00) && (dotnes_header[14] == 0x00) && (dotnes_header[15] == 0x00))
		return DOTNES_VERSION_INES;
	else
		return DOTNES_VERSION_ARCHAIC;
}

enum dotnes_console dotnes_console_type(u8 *dotnes_header)
{
	enum dotnes_version version = dotnes_header_version(dotnes_header);
	if ((dotnes_header[7] & 0x3) == 0x00)
		return DOTNES_CONSOLE_NES;
	else if (dotnes_header[7] & 0x01)
		return DOTNES_CONSOLE_VS_SYSTEM;
	else if (dotnes_header[7] & 0x02)
		return DOTNES_CONSOLE_PLAYCHOICE10;
	else if (((dotnes_header[7] & 0x03) == 0x03) && version == DOTNES_VERSION_2DOT0)
		return DOTNES_CONSOLE_EXTENDED;
	else
		return DOTNES_CONSOLE_ERROR;
}

enum dotnes_tvsystem dotnes_tv_system(u8 *dotnes_header)
{
	enum dotnes_version version = dotnes_header_version(dotnes_header);

	if (version == DOTNES_VERSION_INES) {
		if ((dotnes_header[9] & 0x01) == 0x00)
			return DOTNES_TVSYSTEM_NTSC_RP2C02;
		else
			return DOTNES_TVSYSTEM_PAL_RP2C07;
	} else if (version == DOTNES_VERSION_2DOT0) {
		if ((dotnes_header[12] & 0x03) == 0x00)
			return DOTNES_TVSYSTEM_NTSC_RP2C02;
		else if ((dotnes_header[12] & 0x03) == 0x01)
			return DOTNES_TVSYSTEM_PAL_RP2C07;
		else if ((dotnes_header[12] & 0x03) == 0x02)
			return DOTNES_TVSYSTEM_MULTIPLE_REGIONS;
		else
			return DOTNES_TVSYSTEM_DENDY_UA6538;
	} else {
		return DOTNES_TVSYSTEM_ERROR;
	}
}

u8 dotnes_valid_constant(u8 *dotnes_header)
{
	if ( (dotnes_header[0] == 'N') && (dotnes_header[1] == 'E') && (dotnes_header[2] == 'S') && dotnes_header[3] == 0x1A)
		return true;
	return false;
}

u8 dotnes_prg_rom_low_size(u8 *dotnes_header)
{
	return dotnes_header[4];
}

u8 dotnes_chr_rom_low_size(u8 *dotnes_header)
{
	return dotnes_header[5];
}

u8 dotnes_prg_ram_size(u8 * dotnes_header)
{
	enum dotnes_version version = dotnes_header_version(dotnes_header);
	u8 shift = 0;

	if (version == DOTNES_VERSION_INES) {
		return dotnes_header[8];
	} else if (version == DOTNES_VERSION_2DOT0) {
		shift = dotnes_header[10] & 0x0F;
		return shift;
	} else {
		return 0;
	}
}

u8 dotnes_nametable_arrangement(u8 *dotnes_header)
{
	return dotnes_header[6] & 0x01;
}

u8 dotnes_persistent_memory(u8 *dotnes_header)
{
	return dotnes_header[6] & 0x02;

}

u8 dotnes_trainer(u8 *dotnes_header)
{
	return dotnes_header[6] & 0x04;

}

u8 dotnes_alternative_nametable_layout(u8 *dotnes_header)
{
	return dotnes_header[6] & 0x08;

}

u8 dotnes_mapper_number_lower_nibble(u8 *dotnes_header)
{
	return (dotnes_header[6] & 0xF0) >> 4;
}

u8 dotnes_mapper_number_upper_nibble(u8 *dotnes_header)
{
	return (dotnes_header[7] & 0xF0) >> 4;
}

u8 dotnes2dot0_mapper_upper_nibble(u8 *dotnes_header)
{
	return dotnes_header[8] & 0x0F;
}

u8 dotnes2dot0_submapper(u8 *dotnes_header)
{
	return (dotnes_header[8] & 0xF0) >> 4;
}

u8 dotnes2dot0_prg_rom_high_size(u8 *dotnes_header)
{
	return dotnes_header[9] & 0x0F;
}

u8 dotnes2dot0_chr_rom_high_size(u8 *dotnes_header)
{
	return (dotnes_header[9] & 0xF0) >> 4;

}

u8 dotnes2dot0_chr_ram_size(u8 * dotnes_header)
{
	u8 shift = dotnes_header[11] & 0x0F;
	return shift;
}

u8 dotnes2dot0_prg_nvram_size(u8 *dotnes_header)
{
	u8 shift = (dotnes_header[10] & 0xF0) >> 4;
	return shift;
}

u8 dotnes2dot0_chr_nvram_size(u8 *dotnes_header)
{
	u8 shift = (dotnes_header[11] & 0xF0) >> 4;
	return shift;
}

u8 dotnes2dot0_ppu_type_vs_system(u8 *dotnes_header)
{
	return dotnes_header[13] & 0x0F;
}

u8 dotnes2dot0_hardware_type_vs_system(u8 *dotnes_header)
{
	return (dotnes_header[13] & 0xF0) >> 4;
}

u8 dotnes2dot0_extended_console_type(u8 *dotnes_header)
{
	return dotnes_header[13] & 0x0F;

}

u8 dotnes2dot0_miscellaneous_roms(u8 *dotnes_header)
{
	return dotnes_header[14] & 0x03;
}

u8 dotnes2dot0_default_expansion_device(u8 *dotnes_header)
{
	return dotnes_header[15] & 0x7F;
}
