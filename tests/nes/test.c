#include "./../../../include/chips/cpu6502.h"
#include "./../../../include/chips/memory.h"
#include "./../../../include/chips/nes/nes_cassette.h"
#include <stdio.h>

// Global just for facility
struct	cpu6502 cpu;
struct	memory rom;
struct  memory ram;

// Check the rom size before storing it to the memory


u8 readbus(void *emulator, u16 addr);
void writebus(void *emulator, u16 addr, u8 data);

int main() {
	enum   nes_cassette_errno cassette_status = 0;
	struct nes_cassette cassette;
	const  char *romfile = "./roms/mario.nes";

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
		fprintf(stderr, "Error: Allocating the memories to cassette has failed\n");
		exit(EXIT_FAILURE);
	}
	nes_cassette_print_infos(&cassette);
	nes_cassette_erase(&cassette);
	return 0;
}




/*
u8 readbus(void *emulator, u16 addr)
{
	struct cpu6502 *cpu = emulator;
	cpu->cycles++;
	cpu->read_write = CPU6502_FLAG_READ;
}

void writebus(void *emulator, u16 addr, u8 data)
{
	struct cpu6502 *cpu = emulator;
	cpu->cycles++;
	cpu->read_write = CPU6502_FLAG_WRITE;
}
*/
