PRJ_DIR = `pwd`
NAME = bare
XLEN = 32
TOOLCHAIN = riscv32-unknown-elf
DES_CFG = HESP32AU1V000
BOARD_CFG = SIM
CC = ${TOOLCHAIN}-gcc
AR = ${TOOLCHAIN}-ar
LD = ${TOOLCHAIN}-ld
CFLAGS = -O1 -nostartfiles -fstrict-volatile-bitfields -march=rv${XLEN}i
CFLAGS += -Woverflow 
CFLAGS += -DXLEN=${XLEN} -DCONFIG_${DES_CFG} -DBOARD_${BOARD_CFG}
LIB_HERD_PATH = ../lib-herd
INCLUDE = -I${LIB_HERD_PATH}/src/
INCLUDE += -I${LIB_HERD_PATH}/src/hw/
INCLUDE += -I${LIB_HERD_PATH}/src/sys/
INCLUDE += -I${LIB_HERD_PATH}/src/driver/
ELF2HEX = ../../tools/elf2hex.py

export PRJ_DIR TOOLCHAIN CC AR CFLAGS NAME ELF2HEX

include ${LIB_HERD_PATH}/board/${BOARD_CFG}.mk

build-dir:
	mkdir -p ${PRJ_DIR}/obj
	mkdir -p ${PRJ_DIR}/lib
	mkdir -p ${PRJ_DIR}/elf
	mkdir -p ${PRJ_DIR}/hex
	mkdir -p ${PRJ_DIR}/lst

libs: build-dir
	make -C ${LIB_HERD_PATH} all
	mv ${LIB_HERD_PATH}/lib/lib-herd.a lib/

elf: libs
	${CC} $(CFLAGS) ${INCLUDE} -c src/start.S -o obj/start.o
	${CC} $(CFLAGS) ${INCLUDE} -c src/main/init.c -o obj/init.o
	${CC} $(CFLAGS) ${INCLUDE} -c src/main/main.c -o obj/main.o
#	${LD} -static -T script.ld obj/*.o lib/*.a -o ${PRJ_DIR}/elf/${NAME}.elf
	${CC} $(CFLAGS) ${INCLUDE} -T ${LIB_HERD_PATH}/board/${BOARD_CFG}.ld obj/*.o lib/*.a -o ${PRJ_DIR}/elf/${NAME}.elf

lst: elf
	${TOOLCHAIN}-objdump -D ${PRJ_DIR}/elf/${NAME}.elf -M numeric > ${PRJ_DIR}/lst/${NAME}.lst

clean:
	make -C ${LIB_HERD_PATH} clean
	rm -rf obj/
	rm -rf lib/
	rm -rf elf/
	rm -rf lst/
	rm -rf hex/
