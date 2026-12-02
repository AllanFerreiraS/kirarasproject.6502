-- SingleStepTests --

How to use:
- Go to the SingleStepTests repository (link below).
- Download the json files of the derivative you want to test. For example, if you will test
    for the `Ricoh2A03/7` microprocessor, then download all of the json files inside the path `nes6502/v1`.
- Add all of the json files inside the singlesteptests folder `sources/<derivative>`, where `<derivative>`
    is the 6502 cpu derivative you want to test. Then if you chose the `Ricoh2A03/7`, add all of the json
    files in the path `sources/nes6502`.
- `cd` to the singlesteptests folder.
- Execute `make all` to build the executable.
- Execute `./singlesteptests` to see the help message.

Sources:
- SingleStepTests by SingleStepTests: https://github.com/SingleStepTests/65x02
- 6502-OPCODES by andrewthecodertx: https://github.com/andrewthecodertx/6502-OPCODES
