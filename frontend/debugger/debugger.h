#ifndef DEBUGGER_H_
#define DEBUGGER_H_
#include "./../disassemble/disassemble.h"
#include "./../terminal_ui/terminal_ui.h"
#include "./../../include/utils.h"
#include "./../../include/chips/memory.h"
#include "./../../include/chips/cpu6502.h"

u0 debugger_print_formated_flags(const char *label, u8 flag);
u0 debugger_terminal_run(struct cpu6502 *cpu, struct memory * memory, struct disasm_list *asm_list, u8 stop);
u0 debugger_terminal_prepare();
u0 debugger_terminal_finish();

#endif
