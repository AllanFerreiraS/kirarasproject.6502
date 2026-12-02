#include "./include/chips/cpu6502.h"
#include "./include/chips/memory.h"
#include "./include/chips/nes/nes_cassette.h"
#include <stdio.h>

int main(int argc, const char *argv[]) {
	enum   nes_cassette_errno cassette_status = 0;
	struct nes_cassette cassette;
	const  char *romfile = NULL;

	if (argc == 1) {
		fprintf(stderr, "Error: No path to ROM inserted.\n");
		exit(EXIT_FAILURE);
	}

	romfile = argv[1];

	printf("Loading: %s\n\n", romfile);
	cassette_status = nes_cassette_load(romfile, &cassette);
	if (cassette_status == NES_CASSETTE_ERRNO_FILE_NULL) {
		fprintf(stderr, "Error: Rom File returned NULL\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_MALLOC_NULL) {
		fprintf(stderr, "Error: Malloc failed\n");
		exit(EXIT_FAILURE);
	}else if (cassette_status == NES_CASSETTE_ERRNO_NOT_INES_FILE) {
		fprintf(stderr, "Error: Not a INES file\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_PRG_ROM_SIZE_EXCEEDED) {
		fprintf(stderr, "Error: PRG-ROM Size exceeds 32 bits integer\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_PRG_ROM_SIZE_ZERO) {
		fprintf(stderr, "Error: PRG-ROM Size is zero.\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_CHR_ROM_SIZE_EXCEEDED) {
		fprintf(stderr, "Error: CHR-ROM Size exceeds 32 bits integer\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_UNKOWN_CONSOLE) {
		fprintf(stderr, "Error: Unkown Console Type\n");
		exit(EXIT_FAILURE);
	}  else if (cassette_status == NES_CASSETTE_ERRNO_UNKOWN_TVSYSTEM) {
		fprintf(stderr, "Error: Unkown TV System Type\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_STRUCT_MEMORY) {
		fprintf(stderr, "Error: Struct Memory returned an error\n");
		exit(EXIT_FAILURE);
	} else if (cassette_status == NES_CASSETTE_ERRNO_FILE_HEADER_SIZE_MATCH) {
		fprintf(stderr, "Error: NES Header sizes infos does not match with ROM file size.\n");
		exit(EXIT_FAILURE);
	}
	nes_cassette_print_infos(&cassette);

	printf("\n== PRG-ROM ==\n");
	printf("%08x:  ", 0);
	for (u32 i = 0; i < cassette.prg_rom.size; i++) {
		if ((i > 0) && (i % 0x10 == 0)){
			printf("\n");
			printf("%08x:  ", i);
		}
		printf("%02x ", memory_read(&(cassette.prg_rom), i));
	}

	printf("\n== CHR-ROM ==\n");
	printf("%08x:  ", 0);
	for (u32 i = 0; i < cassette.chr_rom.size; i++) {
		if ((i > 0) && (i % 0x10 == 0)){
			printf("\n");
			printf("%08x:  ", i);
		}
		printf("%02x ", memory_read(&(cassette.chr_rom), i));
	}

	nes_cassette_erase(&cassette);
	return 0;
}
