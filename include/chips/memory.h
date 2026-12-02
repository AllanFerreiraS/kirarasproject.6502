/*
 * memory.h - Memory Management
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

#ifndef MEMORY_H_
#define MEMORY_H_

#include "./../utils.h"

#define	MEMORY_TYPE_ROM		0
#define MEMORY_TYPE_RAM		1
#define MEMORY_TARGET_PGR	0
#define MEMORY_TARGET_CHR	1

struct memory {
	u8  *data;
	u8  type;	// ROM or RAM
	u8  target;	// PGR or CHR
	u32 size;
};

enum memory_errno {
	MEMORY_ERRNO_OK = 0,
	MEMORY_ERRNO_WRONG_TYPE,
	MEMORY_ERRNO_WRONG_TARGET,
	MEMORY_ERRNO_ALLOC_FAILED,
	MEMORY_ERRNO_FILE_NULL,
	MEMORY_ERRNO_FSEEK_FAILED,
	MEMORY_ERRNO_FREAD_FAILED,
	MEMORY_ERRNO_SEGFAULT,
	MEMORY_ERRNO_WRITE_ROM
};

enum memory_errno memory_alloc(struct memory *m, u8 type, u8 target, u32 size);
u0 memory_free(struct memory *m);
enum memory_errno memory_rom_burn(struct memory *m, const char *rom, u32 file_init, u32 addr_init);
u8   memory_read(struct memory *m, u32 address);
u0 memory_write(struct memory *m, u32 address, u8 data);
u0 memory_erase(struct memory *m, u8 data);
u8   memory_isalloc(struct memory *m);
u8   memory_gettype(struct memory *m);
u8   memory_gettarget(struct memory *m);
u32  memory_getsize(struct memory *m);
#endif

