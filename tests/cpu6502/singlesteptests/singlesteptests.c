/*
 * singlesteptests.c The SingleStepTests
 *
 * The purpose of the singlesteptest is to test individualy the opcodes of the
 * cpu 6502 and its derivatives. Each opcode is tested with 10000 tests scenario.
 *
 * The actual SingleStepTests (link below) tests all opcodes from 0x00 to 0xFF,
 * but at the momment, I will not implemment the illegal opcodes, so I'm filtering the list to
 * use only the legal opcodes. Changes may be made in future changes.
 *
 * How to use it:
 * - Make sure you have all the json content inside the folder 'sources'. See the README.md for
 *	more informations.
 * - Inside the folder 'singlesteptests' run 'make all'.
 * - run ./singlesteptests.bin to read the help message.
 *
 * Sources:
 * - SingleStepTests by SingleStepTests: https://github.com/SingleStepTests/65x02
 * - 6502-OPCODES by andrewthecodertx: https://github.com/andrewthecodertx/6502-OPCODES
 *
 */

#include "./tests/machines/machine_test/machine_test.h"
#include "./thirdparty/cJson/cJSON.h"
#include <stdio.h>
#include <string.h>

#define FILE_LABEL		"[SingleStepTests]:"
#define FILE_LABEL_SUCCESS	"[SingleStepTests Success]:"
#define FILE_LABEL_ERROR	"[SingleStepTests Error]:"
#define TOTAL_TESTS		10000
#define ERROR_MESSAGE_SIZE	256

typedef struct {
	u16 passed;
	u16 failed;
} passed_failed_counter;

// Store the name of the test and what error occurred.
typedef struct {
	char *test_name;
	char *error;
} feedback;

extern u16 c_cycles[3 * 256];
extern u16 c_cycles_i;

// Others Function
static char *allocate_message_error(u0);
static u0 set_reg_error(const char *reg_name, uint64_t got, uint64_t expected, char **error_message);

// JSON ACCESS
static char *get_json_content(const char *filename);
static u8 get_json_test_name(cJSON **test, char **test_name);
static u8 get_json_legal_opcodes(u8 *arr, u16 *size);
static u8 store_json_cycles(cJSON **test, u16 **cycles_expected, u16 *cycles_size);
static u8 store_json_processor_content(struct cpu6502 *processor, cJSON **test, const char *field);
static u8 store_json_memory_content(struct memory *m, cJSON **test, const char *field);

// Comparisons
static u8 compare_processor(struct cpu6502 *p_cpu, struct cpu6502 *p_expected, char **error_message);
static u8 compare_memory(struct memory *m_mem, struct memory *m_expected, char **error_message);
static u8 compare_cycles(u16 *cycles, u16 size, u16 *cycles_expected, u16 size_expected, char **error_message);

// Init process
static u0 free_feedbacks(feedback *f, u16 size);
static u0 print_results(passed_failed_counter counter, feedback *feedbacks);
static u8 init_test(struct cpu6502 *p_cpu, struct cpu6502 *p_expected, struct memory *m_mem, struct memory *m_expected, cJSON **root);

// Main
static u8 check_input(const char *chosen_test);
static u8 all_files_test(const char *chosen_test, struct machine_test *emulator, struct machine_test *emulator_expected);
static u8 single_file_test(const char *chosen_test, const char *file, struct machine_test *emulator, struct machine_test *emulator_expected);







static u0 u8_decimal_to_binary_string(u8 v, char *b)
{
	u8 i = 0;
	u8 mask = 1;
	for (; i < 8; i++) {
		b[i] = ( (v & (mask << (7-i))) > 0 ) ? '1' : '0';
	}
	b[i] = '\0';

}

static char *allocate_message_error(u0)
{
	return (char *) malloc(ERROR_MESSAGE_SIZE);
}

static char *get_json_content(const char *filename)
{
	FILE *file = fopen(filename, "r");

	if (file == NULL)
        	return NULL;

	// Get File Size
	fseek(file, 0, SEEK_END);
	long file_size = ftell(file);
	fseek(file, 0, SEEK_SET);

	char *buffer = (char *) malloc(file_size + 1);
	fread(buffer, 1, file_size, file);
	buffer[file_size] = '\0';
	fclose(file);

	return buffer;
}

static u8 get_json_test_name(cJSON **test, char **test_name)
{
	cJSON *content = cJSON_GetObjectItemCaseSensitive(*test, "name");

	if (content == NULL) {
		fprintf(stderr, "%s get_json_test_name() got content pointing to NULL.\n", FILE_LABEL_ERROR);
		return false;
	}

	*test_name = content->valuestring;
	return true;
}

static u8 get_json_legal_opcodes(u8 *arr, u16 *size)
{
	u8 return_status = true;
	for (u16 i = 0; i < 0x100; i++)
		arr[i] = 0;
	*size = 0;

	char * content = get_json_content("./sources/list_6502_opcodes/opcodes.json");
	if (content == NULL) {
		fprintf(stderr, "%s get_json_legal_opcodes() -> File \'./list_6502_opcodes/opcodes.json\' not found.\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *root = cJSON_Parse(content);
	if (root == NULL) {
		fprintf(stderr, "%s get_json_legal_opcode() got root pointing to NULL.\n", FILE_LABEL_ERROR);
		return_status = false;
		goto goto_cleanup;
	}

	cJSON *opcodes = cJSON_GetObjectItemCaseSensitive(root, "OPCODES");
	if (! cJSON_IsArray(opcodes)) {
		fprintf(stderr, "%s get_json_legal_opcodes() -> OPCODES is not an array\n", FILE_LABEL_ERROR);
		return_status = false;
		goto goto_cleanup;
	}

	cJSON *entry;
	cJSON_ArrayForEach(entry, opcodes) {

		cJSON *value = cJSON_GetObjectItemCaseSensitive(entry, "opcode");
		if (!cJSON_IsString(value)) {
			fprintf(stderr, "%s get_json_legal_opcodes() -> Invalid OPCODE field value (NOT A STRING).\n", FILE_LABEL_ERROR);
			return_status = false;
			goto goto_cleanup;
		}

		cJSON *illegal = cJSON_GetObjectItemCaseSensitive(entry, "illegal");
		if (!cJSON_IsBool(illegal)) {
			fprintf(stderr, "%s get_json_legal_opcodes() -> Invalid illegal field value (NOT A BOOL).\n", FILE_LABEL_ERROR);
			return_status = false;
			goto goto_cleanup;
		}

		if (! cJSON_IsTrue(illegal) ) {
			arr[(*size)++] = (u8) strtol(value->valuestring, NULL, 0);
		}
	}

goto_cleanup:
	cJSON_Delete(root);
	free(content);
	return return_status;
}

static u8 store_json_cycles(cJSON **test, u16 **cycles_expected, u16 *cycles_size)
{
	cJSON 	 *content = cJSON_GetObjectItemCaseSensitive(*test, "cycles");
	cJSON 	 *entry;

	u16 *c;
	u8  cycle_arr_size = 0;
	u16 i = 0;

	if (content == NULL) {
		fprintf(stderr, "%s store_json_cycles() got a NULL content.\n", FILE_LABEL_ERROR);
		return false;
	}

	cycle_arr_size = (u8) cJSON_GetArraySize(content);
	c = (u16 *) malloc(3 * cycle_arr_size * sizeof(u16));

	cJSON_ArrayForEach(entry, content) {
		cJSON * addr 		= cJSON_GetArrayItem(entry, 0);
		cJSON * value		= cJSON_GetArrayItem(entry, 1);
		cJSON * read_write	= cJSON_GetArrayItem(entry, 2);

		if (!cJSON_IsNumber(addr) || !cJSON_IsNumber(value) || !cJSON_IsString(read_write)) {
			fprintf(stderr, "%s store_json_cycles() got invalid addr/value/read_write values.\n", FILE_LABEL_ERROR);
			free(c);
			return false;
		}

		c[i++] = (u16) addr->valueint;
		c[i++] = (u16) value->valueint;
		c[i++] = (u16) ((strcmp((char *)read_write->valuestring, "write") == 0) ? CPU6502_FLAG_WRITE : CPU6502_FLAG_READ);
	}

	*cycles_expected = c;
	*cycles_size 	 = (u16) cycle_arr_size * 3;
	return true;
}

static u8 store_json_processor_content(struct cpu6502 *processor, cJSON **test, const char *field)
{
	cJSON *content 	= cJSON_GetObjectItemCaseSensitive(*test, field);

	if (content == NULL) {
		fprintf(stderr, "%s store_json_processor_content() got a NULL content.\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *pc = cJSON_GetObjectItemCaseSensitive(content, "pc");
	if (!cJSON_IsNumber(pc)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'PC\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *s = cJSON_GetObjectItemCaseSensitive(content, "s");
	if (!cJSON_IsNumber(s)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'S\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *a = cJSON_GetObjectItemCaseSensitive(content, "a");
	if (!cJSON_IsNumber(a)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'A\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *x = cJSON_GetObjectItemCaseSensitive(content, "x");
	if (!cJSON_IsNumber(x)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'X\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *y = cJSON_GetObjectItemCaseSensitive(content, "y");
	if (!cJSON_IsNumber(y)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'Y\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *p = cJSON_GetObjectItemCaseSensitive(content, "p");
	if (!cJSON_IsNumber(p)) {
		fprintf(stderr, "%s store_json_processor_content() got an invalid initial \'P\' value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
		return false;
	}

	processor->reg_pc	= (u16) 	pc->valueint;
	processor->reg_sp 	= (u8)  	s->valueint;
	processor->reg_a 	= (u8) 	a->valueint;
	processor->reg_x 	= (u8) 	x->valueint;
	processor->reg_y 	= (u8) 	y->valueint;
	processor->reg_p 	= (u8) 	p->valueint;
	processor->cycles	= 0;

	return true;
}

static u8 store_json_memory_content(struct memory *m, cJSON **test, const char *field)
{
	cJSON *content 	= cJSON_GetObjectItemCaseSensitive(*test, field);

	memory_erase(m, 0x00);

	if (content == NULL) {
		fprintf(stderr, "%s store_json_memory() got a NULL content.\n", FILE_LABEL_ERROR);
		return false;
	}

	cJSON *ram = cJSON_GetObjectItemCaseSensitive(content, "ram");
	cJSON *entry;

	cJSON_ArrayForEach(entry, ram) {
		cJSON * addr 	= cJSON_GetArrayItem(entry, 0);
		cJSON * value	= cJSON_GetArrayItem(entry, 1);

		if (!cJSON_IsNumber(addr) || !cJSON_IsNumber(value)) {
			fprintf(stderr, "%s store_json_memory_content got a invalid memory addr/value (NOT NUMERIC).\n", FILE_LABEL_ERROR);
			return false;
		}

		memory_write(m, (u16)addr->valueint, (u8)value->valueint);
	}

	return true;
}

static u0 set_reg_error(const char *reg_name, uint64_t got, uint64_t expected, char **error_message)
{
	*error_message = allocate_message_error();
	char got_bin[9] = {0};
	char expected_bin[9] = {0};

	if (*error_message == NULL)
		return;
	if ( strcmp(reg_name,"P") == 0 ) {
		u8_decimal_to_binary_string((u8) got, got_bin);
		u8_decimal_to_binary_string((u8) expected, expected_bin);
		snprintf(*error_message, ERROR_MESSAGE_SIZE, "PROCESSOR REG_%s: got %lu (0b%s) expected %lu (0b%s).\n", reg_name, got, got_bin, expected, expected_bin);
		return;
	} else {
		snprintf(*error_message, ERROR_MESSAGE_SIZE, "PROCESSOR REG_%s: got %lu expected %lu.\n", reg_name, got, expected);
	}
	return;
}

static u8 compare_processor(struct cpu6502 *p_cpu, struct cpu6502 *p_expected, char **error_message)
{
	if (! (p_cpu->reg_pc == p_expected->reg_pc) ) {
		set_reg_error("PC", p_cpu->reg_pc, p_expected->reg_pc, error_message);
		return false;
	}

	if (! (p_cpu->reg_sp == p_expected->reg_sp) ) {
		set_reg_error("SP", p_cpu->reg_sp, p_expected->reg_sp, error_message);
		return false;
	}

	if (! (p_cpu->reg_a == p_expected->reg_a) ) {
		set_reg_error("A", p_cpu->reg_a, p_expected->reg_a, error_message);
		return false;
	}

	if (! (p_cpu->reg_x == p_expected->reg_x) ) {
		set_reg_error("X", p_cpu->reg_x, p_expected->reg_x, error_message);
		return false;
	}

	if (! (p_cpu->reg_y == p_expected->reg_y) ) {
		set_reg_error("Y", p_cpu->reg_y, p_expected->reg_y, error_message);
		return false;
	}

	if (! (p_cpu->reg_p == p_expected->reg_p) ) {
		set_reg_error("P", p_cpu->reg_p, p_expected->reg_p, error_message);
		return false;
	}

	return true;
}

static u8 compare_memory(struct memory *m_mem, struct memory *m_expected, char **error_message)
{
	u8 data_old, data_new;
	data_old = data_new = 0;

	for (u32 i = 0; i < m_mem->size; i++) {
		data_old = memory_read(m_mem, i);
		data_new = memory_read(m_expected, i);
		if (data_old != data_new) {
			*error_message = allocate_message_error();
			snprintf(*error_message, ERROR_MESSAGE_SIZE, "MEMORY: got memory[%d]=%d expected memory[%d]=%d\n", i, data_old, i, data_new);
			return false;
		}
	}
	return true;
}

static u8 compare_cycles(u16 *cycles, u16 size, u16 *cycles_expected, u16 size_expected, char **error_message)
{
	if (size != size_expected) {
		*error_message = allocate_message_error();
		snprintf(*error_message, ERROR_MESSAGE_SIZE, "CYCLES COUNTER: got %d expected %d.\n", size/3, size_expected/3);
		return false;
	}

	for (u8 i = 0; i < (size_expected / 3); i++)
		for (u8 j = 0; j < 3; j++)
			if (cycles[j + (i * 3)] != cycles_expected[j + (i * 3)]) {
				*error_message = allocate_message_error();
				snprintf(*error_message, ERROR_MESSAGE_SIZE, "CYCLES: got [%d, %d, %d] expected [%d, %d, %d].\n", cycles[0 + (i * 3)], cycles[1 + (i * 3)], cycles[2 + (i * 3)], cycles_expected[0 + (i * 3)], cycles_expected[1 + (i * 3)], cycles_expected[2 + (i * 3)]);
				return false;
		}
	return true;
}

static u0 free_feedbacks(feedback *f, u16 size)
{
	for (u16 i = 0; i < size; i++)
		if (f[i].error != NULL)
			free(f[i].error);
}

static u0 print_results(passed_failed_counter counter, feedback *feedbacks)
{
	char flag;

	printf("%s Results: [%u/%u]\n", FILE_LABEL, counter.passed, TOTAL_TESTS);
	printf("%s Errors: ", FILE_LABEL);

	if (counter.failed == 0) {
		printf("NONE!!!\n");
	}
	else {
		printf("%d.\n", counter.failed);
		for (u16 i = 0; i < counter.failed; i++) {
			printf("Test Name: %s -> ", feedbacks[i].test_name);
			if (feedbacks[i].error == NULL)
				printf("It's not possible to show the error message.\n");
			else
				printf("%s\n", feedbacks[i].error);
			printf("Press any for next (q for exit): ");
			scanf("%c", &flag);
			if (flag == 'q')
				break;
		}
	}
}

static u8 init_test(struct cpu6502 *p_cpu, struct cpu6502 *p_expected, struct memory *m_mem, struct memory *m_expected, cJSON **root)
{
	cJSON			*test;
	passed_failed_counter	counter;
	feedback		feedbacks[TOTAL_TESTS];
	char			*test_name	= NULL;
	char			*error_message	= NULL;
	u16			*cycles_expected= NULL;
	u16			cycles_expected_size = 0;

	counter.passed = 0;
	counter.failed = 0;

	printf("%s Testing...\n", FILE_LABEL);
	cJSON_ArrayForEach(test, *root) {

		if (! store_json_processor_content(p_cpu, &test, "initial") ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		if (! store_json_processor_content(p_expected, &test, "final") ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		if (! store_json_memory_content(m_mem, &test, "initial") ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		if (! store_json_memory_content(m_expected, &test, "final") ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		if (! store_json_cycles(&test, &cycles_expected, &cycles_expected_size) ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		if (! get_json_test_name(&test, &test_name) ) {
			free_feedbacks(feedbacks, counter.failed);
			return false;
		}

		cpu6502_opcode_execute(p_cpu);

		// The SingleStepTests does not simulate INTERRUPTS
		//cpu6502_interrupt_handle_request_if_any(p_cpu);

		if (! compare_processor(p_cpu, p_expected, &error_message) ) {
			feedbacks[counter.failed].test_name = test_name;
			feedbacks[counter.failed].error = error_message;
			counter.failed++;
			goto goto_end;
		}

		if (! compare_memory(m_mem, m_expected, &error_message) ) {
			feedbacks[counter.failed].test_name = test_name;
			feedbacks[counter.failed].error = error_message;
			counter.failed++;
			goto goto_end;
		}

		if (! compare_cycles(c_cycles, c_cycles_i, cycles_expected, cycles_expected_size, &error_message)
 ) {
			feedbacks[counter.failed].test_name = test_name;
			feedbacks[counter.failed].error = error_message;
			counter.failed++;
			goto goto_end;
		}

		counter.passed++;

goto_end:
		//Preparing cycles for next process
		free(cycles_expected);
		cycles_expected_size = 0;
		c_cycles_i = 0;
	}

	print_results(counter, feedbacks);
	free_feedbacks(feedbacks, counter.failed);
	return true;
}

static u8 check_input(const char *chosen_test)
{
	if ( strcmp(chosen_test, "6502") == 0 )
		return true;
	else if ( strcmp(chosen_test, "nes6502") == 0 )
		return true;
	return false;
}

static u8 all_files_test(const char *chosen_test, struct machine_test *emulator, struct machine_test *emulator_expected)
{
	u8  return_status = true;
	u8  arr[U8_SIZE] = {0};
	u16 arr_size = 0;
	u16 file_counter = 0;

	if (! get_json_legal_opcodes(arr, &arr_size) )
		return false;

	for (u16 i = 0; i < arr_size; i++) {

		char *filename = allocate_message_error();
		snprintf(filename, ERROR_MESSAGE_SIZE, "./sources/%s/%02x.json", chosen_test, arr[i]);

		printf("%s OPCODE %02x selected for test.\n", FILE_LABEL, arr[i]);

		char *content = get_json_content(filename);
		if (content == NULL) {
			fprintf(stderr, "%s get_json_content() returned NULL instead of pointing to \'%s\'.\n", FILE_LABEL_ERROR, filename);
			return_status = false;
			goto free_memory;
		}

		cJSON *root = cJSON_Parse(content);
		if (root == NULL) {
			fprintf(stderr, "%s cJSON_Parse() returned NULL\n", FILE_LABEL_ERROR);
			return_status = false;
			goto free_memory;
		}

		if (! init_test(&(emulator->cpu), &(emulator_expected->cpu), &(emulator->ram), &(emulator_expected->ram), &root) ) {
			return_status = false;
			goto free_memory;
		}

free_memory:
		if (root != NULL) cJSON_Delete(root);
		if (content != NULL) free(content);
		if (filename != NULL) free(filename);

		if (return_status == false)
			return false;

		file_counter++;
		printf("%s [%d/%d]\n", FILE_LABEL, file_counter, arr_size);
		printf("----------------------------------------------\n");
	}
	return true;
}

static u8 single_file_test(const char *chosen_test, const char *file, struct machine_test *emulator, struct machine_test *emulator_expected)
{
	u8	return_status = true;
	char	*filename = allocate_message_error(); // Preguiça de mudar o nome da função...
	snprintf(filename, ERROR_MESSAGE_SIZE, "./sources/%s/%s.json", chosen_test, file);
	char	*content = get_json_content(filename);

	if (content == NULL) {
		fprintf(stderr, "%s get_json_content returned NULL instead of pointing to file \'%s\'.\n", FILE_LABEL_ERROR, filename);
		return_status = false;
		goto free_memory;
	}

	cJSON *root = cJSON_Parse(content);
	if (root == NULL) {
		fprintf(stderr, "%s cJSON_Parse() returned NULL\n", FILE_LABEL_ERROR);
		return_status = false;
		goto free_memory;
	}

	if (! init_test(&(emulator->cpu), &(emulator_expected->cpu), &(emulator->ram), &(emulator_expected->ram), &root) ) {
		return_status = false;
		goto free_memory;
	}

free_memory:
	if (root != NULL) cJSON_Delete(root);
	if (content != NULL) free(content);
	if (filename != NULL) free(filename);
	return return_status;
}

int main (int argc, const char *argv[])
{
	if ((argc <= 2) || (! check_input(argv[1]))) {
		fprintf(stderr, "%s Incorrect arguments!\n", FILE_LABEL_ERROR);
		fprintf(stderr, "Argument: ./singlesteptests.bin [TEST_TYPE] [OPCODE or ALL]\n");
		fprintf(stderr, "TEST_TYPE:  6502 or nes6502\n");
		fprintf(stderr, "If you want to run a single opcode, type the opcode value without the \'0x\'\n");
		fprintf(stderr, "\tExample: ./singlesteptests nes6502 a9\n");
		fprintf(stderr, "If you want to run all opcodes, type \'all\'\n");
		fprintf(stderr, "\tExample: ./singlesteptests 6502 all\n");
		exit(EXIT_FAILURE);
	}

	const char *chosen_test = argv[1];
	const char *opcode_test = argv[2];

	u8	return_status = true;
	struct	cpu6502	p_cpu = {0}, p_expected = {0};
	struct	memory	m_mem = {0}, m_expected = {0};
	struct	machine_test emu = { .cpu = p_cpu, .ram = m_mem };
	struct	machine_test emu_expected = { .cpu = p_expected, .ram = m_expected };
	enum	memory_errno mstatus;

	if (strcmp(chosen_test, "6502") == 0)
		emu.cpu.derivative = CPU6502_DERIVATIVE_6502;
	else if (strcmp(chosen_test, "nes6502") == 0)
		emu.cpu.derivative = CPU6502_DERIVATIVE_RICOH2A03_7;

	mstatus = memory_alloc(&(emu.ram), MEMORY_TYPE_RAM, MEMORY_TARGET_PGR, U16_SIZE);

	if (mstatus == MEMORY_ERRNO_ALLOC_FAILED) {
		fprintf(stderr, "%s Memory allocation failed.\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	} else if (mstatus == MEMORY_ERRNO_WRONG_TYPE) {
		fprintf(stderr, "%s Wrong Memory Type (ROM or RAM).\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	} else if (mstatus == MEMORY_ERRNO_WRONG_TARGET) {
		fprintf(stderr, "%s Wrong Memory Target (PRG or CHR).\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	}

	mstatus = memory_alloc(&(emu_expected.ram), MEMORY_TYPE_RAM, MEMORY_TARGET_PGR, U16_SIZE);

	if (mstatus == MEMORY_ERRNO_ALLOC_FAILED) {
		fprintf(stderr, "%s Memory allocation failed.\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	} else if (mstatus == MEMORY_ERRNO_WRONG_TYPE) {
		fprintf(stderr, "%s Wrong Memory Type (ROM or RAM).\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	} else if (mstatus == MEMORY_ERRNO_WRONG_TARGET) {
		fprintf(stderr, "%s Wrong Memory Target (PRG or CHR).\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	}


	if (cpu6502_bus_prepare(&(emu.cpu), machine_test_read, machine_test_write, &emu) == CPU6502_ERRNO_BUS_FUNCTION_NULL) {
		fprintf(stderr, "%s Bus Read and/or Bus Write pointers are NULL\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	}

	if (cpu6502_bus_prepare(&(emu_expected.cpu), machine_test_read, machine_test_write, &emu) == CPU6502_ERRNO_BUS_FUNCTION_NULL) {
		fprintf(stderr, "%s Bus Read and/or Bus Write pointers are NULL\n", FILE_LABEL_ERROR);
		exit(EXIT_FAILURE);
	}

	cpu6502_init_manual(&(emu.cpu), 0x0000);
	cpu6502_init_manual(&(emu_expected.cpu), 0x0000);

	if ( strcmp(opcode_test, "all") == 0 ) {
		if (! all_files_test(chosen_test, &emu, &emu_expected) ) {
			fprintf(stderr, "%s all_files_test() returned false.\n", FILE_LABEL_ERROR);
			return_status = false;
			goto free_memory;
		}
	} else {
		if (! single_file_test(chosen_test, opcode_test, &emu, &emu_expected) ) {
			fprintf(stderr, "%s single_file_test() returned false.\n", FILE_LABEL_ERROR);
			return_status = false;
			goto free_memory;
		}
	}

free_memory:
	memory_free(&(emu.ram));
	memory_free(&(emu_expected.ram));
	if (return_status == false)
		exit(EXIT_FAILURE);

	return 0;
}
