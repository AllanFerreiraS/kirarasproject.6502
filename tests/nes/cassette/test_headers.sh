#!/bin/bash
make_nes_header()
{
	echo "${3}" | tr -d ' ' | xxd -r -p > "${2}"
	tail -c +17 "${1}" >> "${2}"
}
make_nes_header "$1" "$2" "$3"
