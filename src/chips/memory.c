/*
 * memory.c - Memory Management
 *
 * Allocate and disallocate, read and write, burn and erase the selected memory.
 * Memory can be of type ROM or RAM, so depending on the type, the behavior changes.
 * For example, it is not allowed to write in memory of type ROM, but you can burn it.
 * RAM can also be burned because it is easier for tests.
 *
 * Memory can also be of different targets, like PRG (program) or CHR (character). These
 * does not change behavior when memory functions are executed, but buses can use it
 * to some kind of operations.
 *
 * How to include:
 * - #include "./include/chips/memory.h"
 *
 * How to use:
 * - Check the 'Examples' folder.
 *
 * References:
 * - https://www.nesdev.org/wiki/CHR_ROM_vs._CHR_RAM
 * - https://www.nesdev.org/wiki/PPU_pattern_tables
 *
 */

#include "./../../include/chips/memory.h"
#include <stdio.h>

#define MEMORY_LABEL_FATAL_ERROR	"[Memory Fatal Error]:"

enum memory_errno memory_alloc(struct memory *m, u8 type, u8 target, u32 size)
{
	if (type > 1)
		return MEMORY_ERRNO_WRONG_TYPE;

	if (target > 1)
		return MEMORY_ERRNO_WRONG_TARGET;

	u8 *data = malloc(size);

	if (data == NULL)
		return MEMORY_ERRNO_ALLOC_FAILED;

	m->data = data;
	m->type = type;
	m->size = size;

	memory_erase(m, 0x00);

	return  MEMORY_ERRNO_OK;
}

u0 memory_free(struct memory *m)
{
	free(m->data);
	m->size = 0;
}

enum memory_errno memory_rom_burn(struct memory *m, const char *rom, u32 file_init, u32 addr_init)
{
	enum memory_errno status = MEMORY_ERRNO_OK;

	if (addr_init >= m->size)
		return MEMORY_ERRNO_SEGFAULT;

	FILE *file = fopen(rom, "rb");

	if (file == NULL)
		return MEMORY_ERRNO_FILE_NULL;

	if (fseek(file, file_init, SEEK_SET) != 0) {
		status = MEMORY_ERRNO_FSEEK_FAILED;
		goto finishing;
	}

	u32 fread_res = fread(&(m->data[addr_init]), sizeof(u8), m->size - addr_init, file);

	fseek(file, 0, SEEK_CUR);
	if ( (fgetc(file) != EOF) && (fread_res < (m->size - addr_init)) ) {
		status = MEMORY_ERRNO_FREAD_FAILED;
		goto finishing;
	}

finishing:
	fclose(file);
	return status;
}

u8 memory_read(struct memory *m, u32 address)
{
	if ((m->size - 1) < address) {
		fprintf(stderr, "%s Memory Address 0x%08x is bigger compared to the memory last address 0x%08x.\n", MEMORY_LABEL_FATAL_ERROR, address, (m->size - 1));
		exit(EXIT_FAILURE);
	}
	return m->data[address];
}

u0 memory_write(struct memory *m, u32 address, u8 data)
{
	if ((m->size - 1) < address) {
		fprintf(stderr, "%s Memory Address 0x%08x is bigger compared to the memory last address 0x%08x.\n", MEMORY_LABEL_FATAL_ERROR, address, (m->size - 1));
		exit(EXIT_FAILURE);
	}

	if (m->type == MEMORY_TYPE_RAM)
		m->data[address] = data;
}

u0 memory_erase(struct memory *m, u8 data)
{
	for (u32 i = 0; i < m->size; i++)
		m->data[i] = data;
}

u8   memory_isalloc(struct memory *m) {
	if (m->data != NULL)
		return true;
	return false;
}

u8   memory_gettype(struct memory *m) {
	return m->type;
}

u8   memory_gettarget(struct memory *m) {
	return m->target;
}

u32   memory_getsize(struct memory *m) {
	return m->size;
}

