#include "./../../../include/chips/nes/nes_cassette.h"
#include <stdio.h>

#define TRAINER_SIZE 512

static u0 get_mapper(u8 *content, struct nes_cassette *c, enum dotnes_version v)
{
	u8 low = dotnes_mapper_number_lower_nibble(content);
	u8 high= dotnes_mapper_number_upper_nibble(content);
	u8 more= dotnes2dot0_mapper_upper_nibble(content);
	u16 mapper = 0;

	if (v == DOTNES_VERSION_ARCHAIC)
		mapper  = (u16) low;
	else if (v == DOTNES_VERSION_INES)
		mapper = (u16) ((high << 4) | low);
	else if (v == DOTNES_VERSION_2DOT0)
		mapper = (u16) ( ((u16) (more << 8)) | ((u16) ((high << 4) | low)) );

	c->infos.mapper = mapper;
}

static u0 get_prg_ram_size(u8 *content, u32 *prg_ram_size, enum dotnes_version v)
{
	u32 size = dotnes_prg_ram_size(content);
	if (v != DOTNES_VERSION_2DOT0)
		size *= KBYTES_8;
	else if (size > 0)
		size = 64 << size;

	*prg_ram_size = size;
}

static u0 get_chr_ram_size(u8 *content, u32 *chr_ram_size, enum dotnes_version v)
{
	u32 size = 0;
	if ( (v != DOTNES_VERSION_2DOT0) && (dotnes_chr_rom_low_size(content) == 0) ) {
		size = KBYTES_8;
	} else if (v == DOTNES_VERSION_2DOT0){
		size = dotnes2dot0_chr_ram_size(content);
		if (size > 0)
			size = 64 << size;
	}

	*chr_ram_size = size;
}

static u0 get_prg_nvram_size(u8 *content, u32 *prg_nvram_size)
{
	u32 size = dotnes2dot0_prg_nvram_size(content);
	if (size > 0)
		size = 64 << size;

	*prg_nvram_size = size;
}

static u0 get_chr_nvram_size(u8 *content, u32 *chr_nvram_size)
{
	u32 size = dotnes2dot0_chr_nvram_size(content);
	if (size > 0)
		size = 64 << size;

	*chr_nvram_size = size;
}

static u0 get_byte_13(u8 *content, struct nes_cassette *c)
{
	if ((content[7] != 0x00) && ((content[7] & 0x03) == DOTNES_CONSOLE_VS_SYSTEM)) {
		c->infos.vssystem_ppu_type = dotnes2dot0_ppu_type_vs_system(content);
		c->infos.vssystem_hardware_type = dotnes2dot0_hardware_type_vs_system(content);
	} else if ((content[7] != 00) && ((content[7] & 0x03) == DOTNES_CONSOLE_EXTENDED)) {
		c->infos.extented_console_type = dotnes2dot0_extended_console_type(content);
	} else {
		c->infos.vssystem_ppu_type = 0x00;
		c->infos.vssystem_hardware_type = 0x00;
		c->infos.extented_console_type = 0x00;
	}
	return;
}

static enum nes_cassette_errno get_prg_rom_size(u8 *content, u32 *prg_rom_size, enum dotnes_version v)
{	u8 low = 0;
	u8 high = 0;
	u64 size = 1;
	if (v != DOTNES_VERSION_2DOT0) {
		size = dotnes_prg_rom_low_size(content) * KBYTES_16;
	} else {
		low = dotnes_prg_rom_low_size(content);
		high = dotnes2dot0_prg_rom_high_size(content);
		if (high == 0x0F) {
			if (((low & 0xFC) >> 2) >= 32)
				return NES_CASSETTE_ERRNO_PRG_ROM_SIZE_EXCEEDED;
			for (u8 i = 0; i < ((low & 0xFC) >> 2); i++)
				size *= 2;
			size *= ((low & 0x03) * 2 + 1);
			if (size > U32_SIZE - 1)
				return NES_CASSETTE_ERRNO_PRG_ROM_SIZE_EXCEEDED;

		} else {
			size = (u32) (((u32) (high << 8)) | ((u32) low)) * KBYTES_16;
		}
	}

	*prg_rom_size = (u32) size;
	return NES_CASSETTE_ERRNO_OK;
}

static enum nes_cassette_errno get_chr_rom_size(u8 *content, u32 *chr_rom_size, enum dotnes_version v)
{	u8 low = 0;
	u8 high = 0;
	u64 size = 1;
	if (v != DOTNES_VERSION_2DOT0) {
		size = dotnes_chr_rom_low_size(content) * KBYTES_8;
	} else {
		low = dotnes_chr_rom_low_size(content);
		high = dotnes2dot0_chr_rom_high_size(content);
		if (high == 0x0F) {
			if (((low & 0xFC) >> 2) >= 32)
				return NES_CASSETTE_ERRNO_CHR_ROM_SIZE_EXCEEDED;
			for (u8 i = 0; i < ((low & 0xFC) >> 2); i++)
				size *= 2;
			size *= ((low & 0x03) * 2 + 1);
			if (size > U32_SIZE - 1)
				return NES_CASSETTE_ERRNO_CHR_ROM_SIZE_EXCEEDED;

		} else {
			size = (u32) (((u32) (high << 8)) | ((u32) low)) * KBYTES_8;
		}
	}

	*chr_rom_size = (u32) size;
	return NES_CASSETTE_ERRNO_OK;
}

static enum nes_cassette_errno get_rom_header(const char *file_path, u8 **content, u32 *nesfile_size)
{
	FILE *rom = fopen(file_path, "rb");

	if (rom == NULL)
		return NES_CASSETTE_ERRNO_FILE_NULL;

	*content = (u8 *) malloc ( DOTNES_HEADER_SIZE );

	if (*content == NULL)
		return NES_CASSETTE_ERRNO_MALLOC_NULL;

	fseek(rom, 0, SEEK_END);
	*nesfile_size = ftell(rom);
	fseek(rom, 0, SEEK_SET);

	fread(*content, sizeof(u8), DOTNES_HEADER_SIZE, rom);
	return NES_CASSETTE_ERRNO_OK;
}

static enum nes_cassette_errno store_cassette_infos(u8 *content, struct nes_cassette *cassette)
{
	enum dotnes_version ines_version = 0;

	if (content == NULL)
		return NES_CASSETTE_ERRNO_FILE_NULL;
	ines_version = dotnes_header_version(content);

	printf("HEADER: ");
	dotnes_print_header(content);
	printf("\n");

	if (ines_version == DOTNES_VERSION_ARCHAIC)
		printf("== ARCHAIC VERSION ==\n");
	else if (ines_version == DOTNES_VERSION_INES)
		printf("== INES VERSION ==\n");
	else if (ines_version == DOTNES_VERSION_2DOT0)
		printf("== NES 2.0 ==\n");
	else
		printf("== ERROR ==");

	get_mapper(content, cassette, ines_version);

	cassette->infos.nametable_arrangement = dotnes_nametable_arrangement(content);
	cassette->infos.battery_present = dotnes_persistent_memory(content);
	cassette->infos.trainer_present = dotnes_trainer(content);
	cassette->infos.alternative_nametable_present = dotnes_alternative_nametable_layout(content);

	if (ines_version == DOTNES_VERSION_ARCHAIC)
		return NES_CASSETTE_ERRNO_OK;

	cassette->infos.console = dotnes_console_type(content);
	if (cassette->infos.console == DOTNES_CONSOLE_ERROR)
		return NES_CASSETTE_ERRNO_UNKOWN_CONSOLE;

	cassette->infos.tvsystem = dotnes_tv_system(content);
	if (cassette->infos.tvsystem == DOTNES_TVSYSTEM_ERROR)
		return NES_CASSETTE_ERRNO_UNKOWN_TVSYSTEM;

	if (ines_version == DOTNES_VERSION_INES)
		return NES_CASSETTE_ERRNO_OK;

	get_byte_13(content, cassette);

	cassette->infos.submapper = dotnes2dot0_submapper(content);
	cassette->infos.miscellaneous_roms = dotnes2dot0_miscellaneous_roms(content);
	cassette->infos.default_expansion_device = dotnes2dot0_default_expansion_device(content);

	return NES_CASSETTE_ERRNO_OK;
}

static enum nes_cassette_errno get_cassette_chips_size(u8 *content, struct nes_cassette_chips_size *chips_size)
{
	enum nes_cassette_errno status = 0;
	enum dotnes_version ines_version = 0;

	chips_size->prg_rom_size	= 0;
	chips_size->chr_rom_size	= 0;
	chips_size->prg_ram_size	= 0;
	chips_size->prg_nvram_size	= 0;
	chips_size->chr_ram_size	= 0;
	chips_size->chr_nvram_size	= 0;

	if (content == NULL)
		return NES_CASSETTE_ERRNO_FILE_NULL;

	ines_version = dotnes_header_version(content);

	status = get_prg_rom_size(content, &(chips_size->prg_rom_size), ines_version);
	if (status != NES_CASSETTE_ERRNO_OK)
		return status;

	if (chips_size->prg_rom_size == 0)
		return NES_CASSETTE_ERRNO_PRG_ROM_SIZE_ZERO;

	status = get_chr_rom_size(content, &(chips_size->chr_rom_size), ines_version);
	if (status != NES_CASSETTE_ERRNO_OK)
		return status;

	get_chr_ram_size(content, &(chips_size->chr_ram_size), ines_version);

	if (ines_version == DOTNES_VERSION_ARCHAIC)
		return NES_CASSETTE_ERRNO_OK;

	get_prg_ram_size(content, &(chips_size->prg_ram_size), ines_version);

	if (ines_version == DOTNES_VERSION_INES)
		return NES_CASSETTE_ERRNO_OK;

	get_prg_nvram_size(content, &(chips_size->prg_nvram_size));
	get_chr_nvram_size(content, &(chips_size->chr_nvram_size));

	return NES_CASSETTE_ERRNO_OK;
}

static enum memory_errno alloc_cassette_chip(struct memory *chip, u8 type, u8 target, u32 chip_size)
{
	if (chip_size > 0)
		return memory_alloc(chip, type, target, chip_size);
	return MEMORY_ERRNO_OK;
}

static u8 nesfile_size_and_dotnes_header_match(struct nes_cassette_chips_size *chips_size, u8 trainer_present, u32 nesfile_size)
{
	u32 size_info_header = ((u32) 16) + ((u32) (trainer_present ? TRAINER_SIZE : 0)) + ((u32) chips_size->prg_rom_size) + ((u32) + chips_size->chr_rom_size);

	if (nesfile_size >= size_info_header)
		return true;
	return false;
}

static enum memory_errno store_nesfile(const char *rompath, struct nes_cassette *cassette, u32 nesfile_size)
{
	enum memory_errno memory_status = 0;
	u32 addr_init = 0;
	u32 prg_rom_position = ((u32) 16) + ((u32) (cassette->infos.trainer_present ? TRAINER_SIZE : 0));

	memory_status = memory_rom_burn(&(cassette->prg_rom), rompath, prg_rom_position, addr_init);
	if (memory_status != MEMORY_ERRNO_OK)
		return memory_status;

	printf("PRG-ROM START: %08x\n", prg_rom_position);
	printf("PRG-ROM LENGT: %08x\n", memory_getsize(&(cassette->prg_rom)));

	if (! memory_isalloc(&(cassette->chr_rom)) )
		return memory_status;

	u32 chr_rom_position = prg_rom_position + (u32)memory_getsize(&(cassette->prg_rom));

	memory_status = memory_rom_burn(&(cassette->chr_rom), rompath, chr_rom_position, addr_init);
	if (memory_status != MEMORY_ERRNO_OK)
		return memory_status;

	printf("CHR-ROM START: %08x\n", chr_rom_position);
	printf("CHR-ROM LENGT: %08x\n", memory_getsize(&(cassette->chr_rom)));

	return memory_status;
}











// PUBLIC FUNCTIONS
u0 nes_cassette_erase(struct nes_cassette *cassette)
{
	cassette->infos.nametable_arrangement	= 0x00;
	cassette->infos.battery_present		= 0x00;
	cassette->infos.trainer_present		= 0x00;
	cassette->infos.alternative_nametable_present = 0x00;
	cassette->infos.submapper		= 0x00;
	cassette->infos.vssystem_ppu_type	= 0x00;
	cassette->infos.vssystem_hardware_type	= 0x00;
	cassette->infos.extented_console_type	= 0x00;
	cassette->infos.miscellaneous_roms	= 0x00;
	cassette->infos.default_expansion_device = 0x00;
	cassette->infos.mapper			= 0x00;
	cassette->infos.console			= 0x00;
	cassette->infos.tvsystem		= 0x00;

	if (memory_isalloc(&(cassette->prg_rom)))
		memory_free(&(cassette->prg_rom));

	if (memory_isalloc(&(cassette->chr_rom)))
		memory_free(&(cassette->chr_rom));

	if (memory_isalloc(&(cassette->prg_ram)))
		memory_free(&(cassette->prg_ram));

	if (memory_isalloc(&(cassette->prg_nvram)))
		memory_free(&(cassette->prg_nvram));

	if (memory_isalloc(&(cassette->chr_ram)))
		memory_free(&(cassette->chr_ram));

	if (memory_isalloc(&(cassette->chr_nvram)))
		memory_free(&(cassette->chr_nvram));
}

enum nes_cassette_errno nes_cassette_load(const char *rom, struct nes_cassette *cassette)
{
	enum nes_cassette_errno status = 0;
	enum memory_errno memory_status = 0;
	struct nes_cassette_chips_size chips_size;
	u8 *content = NULL;
	u32 nesfile_size = 0;

	status = get_rom_header(rom, &content, &nesfile_size);
	if (status != NES_CASSETTE_ERRNO_OK)
		return status;

	if (! dotnes_valid_constant(content)) {
		status = NES_CASSETTE_ERRNO_NOT_INES_FILE;
		goto free_content;
	}

	nes_cassette_erase(cassette);

	status = store_cassette_infos(content, cassette);
	if (status != NES_CASSETTE_ERRNO_OK)
		goto free_content;

	status = get_cassette_chips_size(content, &chips_size);
	if (status != NES_CASSETTE_ERRNO_OK)
		goto free_content;

	if (! nesfile_size_and_dotnes_header_match(&chips_size, cassette->infos.trainer_present, nesfile_size)) {
		status = NES_CASSETTE_ERRNO_FILE_HEADER_SIZE_MATCH;
		goto free_content;
	}

free_content:
	free(content);
	if (status != NES_CASSETTE_ERRNO_OK)
		return status;

	memory_status = alloc_cassette_chip(&(cassette->prg_rom), MEMORY_TYPE_ROM, MEMORY_TARGET_PGR, chips_size.prg_rom_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

	memory_status = alloc_cassette_chip(&(cassette->chr_rom), MEMORY_TYPE_ROM, MEMORY_TARGET_CHR, chips_size.chr_rom_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

	memory_status = store_nesfile(rom, cassette, nesfile_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;


	memory_status = alloc_cassette_chip(&(cassette->prg_ram), MEMORY_TYPE_ROM, MEMORY_TARGET_CHR, chips_size.prg_ram_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

	memory_status = alloc_cassette_chip(&(cassette->prg_nvram), MEMORY_TYPE_ROM, MEMORY_TARGET_CHR, chips_size.prg_nvram_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

	memory_status = alloc_cassette_chip(&(cassette->chr_ram), MEMORY_TYPE_ROM, MEMORY_TARGET_CHR, chips_size.chr_ram_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

	memory_status = alloc_cassette_chip(&(cassette->chr_nvram), MEMORY_TYPE_ROM, MEMORY_TARGET_CHR, chips_size.chr_nvram_size);
	if (memory_status != MEMORY_ERRNO_OK)
		goto free_cassette_if_error;

free_cassette_if_error:
	if (memory_status != MEMORY_ERRNO_OK) {
		nes_cassette_erase(cassette);
		return NES_CASSETTE_ERRNO_STRUCT_MEMORY;
	}

	return NES_CASSETTE_ERRNO_OK;
}

u0 nes_cassette_print_infos(struct nes_cassette *cassette)
{
	printf("Console: ");
	if (cassette->infos.console == DOTNES_CONSOLE_NES)
		printf("NES\n");
	else if (cassette->infos.console == DOTNES_CONSOLE_VS_SYSTEM)
		printf("VS_SYSTEM\n");
	else if (cassette->infos.console == DOTNES_CONSOLE_PLAYCHOICE10)
		printf("PLAYCHOICE10\n");
	else if (cassette->infos.console == DOTNES_CONSOLE_EXTENDED)
		printf("EXTENDED\n");

	printf("TV System: ");
	if (cassette->infos.tvsystem == DOTNES_TVSYSTEM_NTSC_RP2C02)
		printf("NTSC\n");
	else if (cassette->infos.tvsystem == DOTNES_TVSYSTEM_PAL_RP2C07)
		printf("PAL\n");
	else if (cassette->infos.tvsystem == DOTNES_TVSYSTEM_MULTIPLE_REGIONS)
		printf("MULTIPLE REGIONS\n");
	else if (cassette->infos.tvsystem == DOTNES_TVSYSTEM_DENDY_UA6538)
		printf("DENDY\n");

	printf("Nametable Arrangement: %s\n", (cassette->infos.nametable_arrangement) ? "Horizontal" : "Vertical");
	printf("Contains Persistent Memory: %s\n", (cassette->infos.battery_present) ? "Yes" : "No");
	printf("Contains Trainer: %s\n", (cassette->infos.trainer_present) ? "Yes" : "No");
	printf("Alternative Nametable Layout: %s\n", (cassette->infos.alternative_nametable_present) ? "Yes" : "No");
	printf("Mapper: 0x%03x\n", cassette->infos.mapper);
	printf("Submapper: 0x%02x\n", cassette->infos.submapper);

	printf("Memory allocated:\n");
	if ( memory_isalloc(&(cassette->prg_rom)) )
		printf("\tPRG-ROM: 0x%08x\n", memory_getsize(&(cassette->prg_rom)));
	if ( memory_isalloc(&(cassette->chr_rom)) )
		printf("\tCHR-ROM: 0x%08x\n", memory_getsize(&(cassette->chr_rom)));
	if ( memory_isalloc(&(cassette->prg_ram)) )
		printf("\tPRG-RAM: 0x%08x\n", memory_getsize(&(cassette->prg_ram)));
	if ( memory_isalloc(&(cassette->prg_nvram)) )
		printf("\tPRG-NVRAM: 0x%08x\n", memory_getsize(&(cassette->prg_nvram)));
	if ( memory_isalloc(&(cassette->chr_ram)) )
		printf("\tCHR-RAM: 0x%08x\n", memory_getsize(&(cassette->chr_ram)));
	if ( memory_isalloc(&(cassette->chr_nvram)) )
		printf("\tCHR-NVRAM: 0x%08x\n", memory_getsize(&(cassette->chr_nvram)));

	printf("Especifications according to console type:\n");
	if (cassette->infos.console == DOTNES_CONSOLE_VS_SYSTEM) {
		printf("VS-SYSTEM:\n");
		printf("\tPPU TYPE: 0x%02x\n", cassette->infos.vssystem_ppu_type);
		printf("\tHARDWARE TYPE: 0x%02x\n", cassette->infos.vssystem_hardware_type);
	} else if (cassette->infos.console == DOTNES_CONSOLE_EXTENDED) {
		printf("Extended Console Type:\n");
		printf("\tType: 0x%02x\n", cassette->infos.extented_console_type);
	} else {
		printf("\tNone...\n");
	}

	printf("Miscellaneous Roms: 0x%02x\n", cassette->infos.miscellaneous_roms);
	printf("Default Expansion Device: 0x%02x\n", cassette->infos.default_expansion_device);
	printf("EOF\n");
}

