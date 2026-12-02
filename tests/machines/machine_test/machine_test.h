/*
 * machine_test.h - For my first basic tests
 *
 * The machine_test simulates a basic bus with no address mapping.
 * It was created to be used in the following tests:
 * - singlesteptests.c
 * - klaus2m5_test.c
 * - debugger.c
 *
 * For the singlesteptests, the TESTS_SINGLESTEPTESTS is defined and the global
 * variables 'c_cycles' and 'c_cycles_i' are used to store cycles-by-cycles logs
 * to be compared later by the singlesteptests.
 * For the kalus2m5 test, TESTS_SINGLESTEPTESTS is not defined.
 * For debugger test, FRONTEND_DEBUGGER is defined, so the frontend debugger can be used.
 *
 */

#ifndef _MACHINE_TEST_H_
#define _MACHINE_TEST_H_

#include "./../../../include/chips/cpu6502.h"
#include "./../../../include/chips/memory.h"
#include "./../../../include/buses.h"
#include "./../../../include/utils.h"

struct machine_test {
	struct cpu6502 	cpu;
	struct memory	ram;
};

#ifdef FRONTEND_DEBUGGER
	#include "./../../../frontend/debugger/debugger.h"
	u8 machine_test_monitor_run(struct machine_test *machine, u8 step_by_step, const char *rom, u16 memory_start);
#endif

enum memory_errno machine_test_prepare_memory(struct machine_test *machine, const char *rom, u16 memory_start);
enum cpu6502_errno machine_test_prepare_cpu6502(struct machine_test *machine);

u8 machine_test_run(struct machine_test *machine, const char *rom, u16 memory_start);
u8 machine_test_read(u0 *machine_void, u16 address);
u0 machine_test_write(u0 *machine_void, u16 address, u8 data);

#endif
