PRJ_DIR = `pwd`
NAME = bare
HW_CFG = WAESP32AU1V010
BOARD_CFG = SIM
CC = ${TOOLCHAIN}-gcc
AR = ${TOOLCHAIN}-ar
LD = ${TOOLCHAIN}-gcc
CFLAGS = -O3 -nostartfiles -fstrict-volatile-bitfields
CFLAGS += -Woverflow 
CFLAGS += -DCONFIG_${HW_CFG} -DBOARD_${BOARD_CFG}
LIB_HERD_PATH = ../lib-herd
INCLUDE = -I${LIB_HERD_PATH}/src/
INCLUDE += -I${LIB_HERD_PATH}/src/board/
INCLUDE += -I${LIB_HERD_PATH}/src/hw/
INCLUDE += -I${LIB_HERD_PATH}/src/sys/
INCLUDE += -I${LIB_HERD_PATH}/src/driver/
ELF2HEX = ../../scripts/elf2hex.py

export PRJ_DIR TOOLCHAIN CC AR CFLAGS NAME ELF2HEX

include ${LIB_HERD_PATH}/src/board/${BOARD_CFG}/Makefile
include ${LIB_HERD_PATH}/src/hw/${HW_CFG}/Makefile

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
	${CC} ${CFLAGS} ${INCLUDE} -c src/start.S -o obj/start.o
	${CC} ${CFLAGS} ${INCLUDE} -c src/main/init.c -o obj/init.o
	${CC} ${CFLAGS} ${INCLUDE} -c src/main/main.c -o obj/main.o
#	${LD} -static -T script.ld obj/*.o lib/*.a -o ${PRJ_DIR}/elf/${NAME}.elf
	${LD} ${CFLAGS} ${INCLUDE} -T ${LIB_HERD_PATH}/src/board/${BOARD_CFG}/script.ld obj/*.o lib/*.a -o ${PRJ_DIR}/elf/${NAME}.elf

lst: elf
	${TOOLCHAIN}-objdump -D ${PRJ_DIR}/elf/${NAME}.elf -M numeric > ${PRJ_DIR}/lst/${NAME}.lst

clean:
	make -C ${LIB_HERD_PATH} clean
	rm -rf obj/
	rm -rf lib/
	rm -rf elf/
	rm -rf lst/
	rm -rf hex/
