#ifndef _BUSES_H_
#define _BUSES_H_

#include "./utils.h"
#include <stdio.h>

struct buses {
	u8 (*read_bus)	(u0 *machine, u16 address);
	u0 (*write_bus)	(u0 *machine, u16 address, u8 data);
	u0 *machine;
	u8 previous_data;
};

u16 buses_mirror(u16 address, u16 address_init, u16 size);
u8  buses_addr_in_range(u16 addr, u16 min_addr, u16 max_addr);
u8  buses_openbus(struct buses *bus);
u0  buses_update_previous_data(struct buses *bus, u8 last_data);

#endif
