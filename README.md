SDLog is an STM32L476 project generated with STM32CubeMX and built with a plain Makefile (no IDE).

Requirements:
- arm-none-eabi-gcc (GNU Arm Embedded Toolchain)
- make
Optional:
- stlink-tools or openocd for flashing/debug

Ubuntu:
sudo apt update
sudo apt install -y gcc-arm-none-eabi make
sudo apt install -y stlink-tools openocd

Build:
make -j

Clean:
make clean

Flash (ST-Link):
st-flash write build/SDLog.bin 0x08000000

Flash/Debug (OpenOCD + GDB):
openocd -f interface/stlink.cfg -f target/stm32l4x.cfg
arm-none-eabi-gdb build/SDLog.elf
(gdb) target extended-remote :3333
(gdb) monitor reset halt
(gdb) load
(gdb) continue

Notes:
- CubeMX config: SDLog.ioc
- build outputs go to build/ (SDLog.elf/.bin/.hex)
- gitignore ignores build/, .cache/, compile_commands.json
