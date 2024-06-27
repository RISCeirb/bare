PRJ_PATH = $(shell pwd)
TOP_NAME = bare

TOOLCHAIN = ${HERD_TOOLCHAIN}
BOARD_CFG = SIM
HW_CFG = WAESP32AU1V010
SW_CFG = 0

LIB_PATH = ${PRJ_PATH}/lib/${BOARD_CFG}/${HW_CFG}
OBJ_PATH = ${PRJ_PATH}/obj/${BOARD_CFG}/${HW_CFG}
ELF_PATH = ${PRJ_PATH}/elf/${BOARD_CFG}/${HW_CFG}
HEX_PATH = ${PRJ_PATH}/hex/${BOARD_CFG}/${HW_CFG}
LST_PATH = ${PRJ_PATH}/lst/${BOARD_CFG}/${HW_CFG}

LIB_HERD_PATH = ../lib-herd
LIB_HERD_INCLUDE += -I${LIB_HERD_PATH}/src/boards/
LIB_HERD_INCLUDE += -I${LIB_HERD_PATH}/src/hw/
LIB_HERD_INCLUDE += -I${LIB_HERD_PATH}/src/

CC = ${TOOLCHAIN}-gcc
AR = ${TOOLCHAIN}-ar
LD = ${TOOLCHAIN}-gcc
CFLAGS = -O3 -nostartfiles -fstrict-volatile-bitfields -ffunction-sections -fdata-sections 
CFLAGS += -Woverflow
CFLAGS += -DHW_${HW_CFG} -DBOARD_${BOARD_CFG} ${LIB_HERD_INCLUDE}
LDFLAGS = -nostartfiles -T ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/script.ld -L${LIB_PATH}
LDLIB = -l:lib-herd.a
ELF2HEX = ${HERD_SCRIPTS}/elf2hex.py

export PRJ_PATH TOOLCHAIN BOARD_CFG HW_CFG CC AR CFLAGS ELF2HEX

include ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/Makefile.in
include ${LIB_HERD_PATH}/src/hw/${HW_CFG}/Makefile.in

all: elf
	make hex-boot TOP_NAME=${TOP_NAME}_${SW_CFG}
	make hex-irom TOP_NAME=${TOP_NAME}_${SW_CFG}
	make elf-lst TOP_NAME=${TOP_NAME}_${SW_CFG}

lib-herd: build-dir
	make -C ${LIB_HERD_PATH} all
	cp ${LIB_HERD_PATH}/lib/${BOARD_CFG}/${HW_CFG}/lib-herd.a ${LIB_PATH}

elf: lib-herd
	${CC} ${CFLAGS} -c ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/start.S -o ${OBJ_PATH}/start.o
	${CC} ${CFLAGS} -c ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/init.c -o ${OBJ_PATH}/init.o
#	${CC} ${CFLAGS} -c src/main/init.c -o ${OBJ_PATH}/init.o
	${CC} ${CFLAGS} -c src/main/main.c -o ${OBJ_PATH}/main.o
	${LD} ${LDFLAGS} ${OBJ_PATH}/*.o -o ${ELF_PATH}/${TOP_NAME}_${SW_CFG}.elf ${LDLIB}

build-dir:
	mkdir -p ${LIB_PATH}
	mkdir -p ${OBJ_PATH}
	mkdir -p ${ELF_PATH}
	mkdir -p ${HEX_PATH}
	mkdir -p ${LST_PATH}

clean:
	make -C ${LIB_HERD_PATH} clean
	rm -rf ${LIB_PATH}
	rm -rf ${OBJ_PATH}
	rm -rf ${ELF_PATH}
	rm -rf ${HEX_PATH}
	rm -rf ${LST_PATH}

clean-all:
	make -C ${LIB_HERD_PATH} clean-all
	rm -rf lib/
	rm -rf obj/
	rm -rf elf/
	rm -rf hex/
	rm -rf lst/
