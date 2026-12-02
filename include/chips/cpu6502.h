/*
 * cpu6502.h - NMOS 6502 CPU core
 *
 * Executes the 151 documented opcodes. Illegal opcodes are not implemented yet.
 * Cycles are counted at every bus read and every bus write.
 * Every opcode simulates all of the necessary cycles to execute the opcode, even
 * dummy reads, dummy writes and page wrappers are simulated.
 *
 * Interrupts are also simulated. The cpu6502 detects an IRQ request when the IRQ pin has low value,
 * and the NMI when there is a change of high to low value in the NMI pin. The difference between
 * IRQ and NMI is that the cpu6502 ignores the request if the Interrupt Disable flag is activated.
 * The NMI is handled at the momment that it is requested. So, NMI has a higher priority
 * compared to IRQ.
 *
 * A bug in the Indirect Addressing Mode is also simulated. When a page wrapper is required, instead
 * of changing to the next page, the page remains the same.
 *
 * The cpu6502 can also emulate 6502 derivatives. For example:
 * - The Ricoh2A03/7 does not have Decimal mode.
 * Depending on the derivative, the behavior is applied in the bus level, not cpu level.
 *
 * How to include:
 * - #include "./includes/chips/cpu6502.h"
 *
 * How to use:
 * - Check the 'Examples' folder.
 *
 * References:
 * - https://www.nesdev.org/wiki/CPU (A lot of information about the 6502 processor)
 * - https://github.com/SingleStepTests/65x02 (Helped me implementing accurate cycles)
 *
 */

#ifndef _CPU6502_H_
#define _CPU6502_H_

#include "./../buses.h"
#include "./../utils.h"

// Stack Pointer Start Index
#define CPU6502_STACK_LOWER_ADDR		0x100

// Interrupts Low Addresses
#define CPU6502_INTERRUPT_IRQ_LW_ADDR		0xFFFE
#define CPU6502_INTERRUPT_NMI_LW_ADDR		0xFFFA
#define CPU6502_INTERRUPT_RESET_LW_ADDR		0xFFFC

// Status Pointer Flags
#define CPU6502_STATUS_FLAG_NEG			0x80	// Negative
#define CPU6502_STATUS_FLAG_OVF			0x40	// Overflow
#define CPU6502_STATUS_FLAG_NOEFFECT		0x20	// Literally no effect on the processor
#define CPU6502_STATUS_FLAG_BRK			0x10	// Break
#define CPU6502_STATUS_FLAG_DEC			0x08	// Decimal
#define CPU6502_STATUS_FLAG_INT			0x04	// Interrupt
#define CPU6502_STATUS_FLAG_ZER			0x02	// Zero
#define CPU6502_STATUS_FLAG_CAR			0x01	// Carry
#define CPU6502_STATUS_FLAG_INITIAL_STATE	0x24	// NOEFFECT and INT FLAGS are NOT set

#define CPU6502_FLAG_READ			0x00
#define CPU6502_FLAG_WRITE			0x01

// Interrupt Pins
#define CPU6502_RESET				0x00
#define CPU6502_POWER_UP			0x01
#define CPU6502_IRQ_LOW				0x00
#define CPU6502_IRQ_HIGH			0x01
#define CPU6502_NMI_LOW				0x00
#define CPU6502_NMI_HIGH			0x01

// Addresses Mode Arbitrary Codes
#define CPU6502_ADDR_MODE_IMMEDIATE_CODE	0x00
#define CPU6502_ADDR_MODE_ZERO_PAGE_CODE	0x01
#define CPU6502_ADDR_MODE_ZERO_PAGE_X_CODE	0x02
#define CPU6502_ADDR_MODE_ZERO_PAGE_Y_CODE	0x03
#define CPU6502_ADDR_MODE_ABSOLUTE_CODE		0x04
#define CPU6502_ADDR_MODE_ABSOLUTE_X_CODE	0x05
#define	CPU6502_ADDR_MODE_ABSOLUTE_Y_CODE	0x06
#define CPU6502_ADDR_MODE_INDIRECT_CODE		0x07
#define CPU6502_ADDR_MODE_INDIRECT_X_CODE	0x08
#define CPU6502_ADDR_MODE_INDIRECT_Y_CODE	0x09
#define CPU6502_ADDR_MODE_IMPLIED_CODE		0x10
#define CPU6502_ADDR_MODE_RELATIVE_CODE		0x11
#define CPU6502_ADDR_MODE_ERROR_CODE		0x12

// Others
#define CPU6502_OPCODES_AMOUNT			0x100

enum cpu6502_errno {
	CPU6502_ERRNO_OK = 0,
	CPU6502_ERRNO_ILLEGAL_OPCODE,
	CPU6502_ERRNO_BUS_FUNCTION_NULL
};

enum cpu6502_derivatives {
	CPU6502_DERIVATIVE_6502 = 0,
	CPU6502_DERIVATIVE_RICOH2A03_7
};

struct cpu6502 {
	u8	reg_a;		// A
	u8 	reg_x;		// X
	u8 	reg_y;		// Y
	u8	reg_sp;		//Stack Pointer
	u8	reg_p;		//Status Register
	u16	reg_pc;		//Program Counter

	u8 	irq_pin;	// Low or High Values
	u8	nmi_pin;	// Low or High Values
	u8	nmi_previous;	// Low or High Values
	u8	nmi_request;	// TRUE or FALSE

	u8	read_write;
	u64	cycles;

	struct	buses bus;

	enum cpu6502_derivatives derivative;
};

enum cpu6502_errno cpu6502_bus_prepare(struct cpu6502 *cpu, u8 (*read)(u0 *emulator, u16 addr), u0 (*write)(u0 *emulator, u16 addr, u8 data), u0 *emulator);
u0 cpu6502_init(struct cpu6502 *processor, u8 power_up);
u0 cpu6502_init_manual(struct cpu6502 *processor, u16 reg_pc);
enum cpu6502_errno cpu6502_opcode_execute(struct cpu6502 *processor);
u0 cpu6502_interrupt_handle_request_if_any(struct cpu6502 *processor);
u8 cpu6502_opcode_get_infos(u8 opcode, char **name, char **mode, u8 *mode_code);

u8 cpu6502_rega(struct cpu6502 *cpu);
u8 cpu6502_regx(struct cpu6502 *cpu);
u8 cpu6502_regy(struct cpu6502 *cpu);
u8 cpu6502_regsp(struct cpu6502 *cpu);
u8 cpu6502_regp(struct cpu6502 *cpu);
u16 cpu6502_regpc(struct cpu6502 *cpu);
u8 cpu6502_read_write_status(struct cpu6502 *cpu);

#endif
