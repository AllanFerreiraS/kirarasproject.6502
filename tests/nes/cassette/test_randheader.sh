#!/bin/bash
for i in $(seq 1000); do
	{ printf 'NES\032'; head -c 12 /dev/urandom; tail -c +17 smb.nes; } > fuzz.nes
	./test fuzz.nes 2>&1 | grep -E "runtime error|AddressSanitizer" && echo "bug at $i"
	echo "${i}\n"
done
echo "Done!\n"
