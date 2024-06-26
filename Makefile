PRJ_DIR = $(shell pwd)
TOP_NAME = bare

TOOLCHAIN = ${HERD_TOOLCHAIN}
BOARD_CFG = SIM
HW_CFG = WAESP32AU1V010
SW_CFG = 0

LIB_DIR = ${PRJ_DIR}/lib/${BOARD_CFG}/${HW_CFG}
OBJ_DIR = ${PRJ_DIR}/obj/${BOARD_CFG}/${HW_CFG}
ELF_DIR = ${PRJ_DIR}/elf/${BOARD_CFG}/${HW_CFG}
HEX_DIR = ${PRJ_DIR}/hex/${BOARD_CFG}/${HW_CFG}
LST_DIR = ${PRJ_DIR}/lst/${BOARD_CFG}/${HW_CFG}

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
LDFLAGS = -nostartfiles -T ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/script.ld -L${LIB_DIR}
LDLIB = -l:lib-herd.a
ELF2HEX = ${HERD_SCRIPTS}/elf2hex.py

export PRJ_DIR TOOLCHAIN BOARD_CFG HW_CFG CC AR CFLAGS ELF2HEX

include ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/Makefile.in
include ${LIB_HERD_PATH}/src/hw/${HW_CFG}/Makefile.in

all: elf
	make hex-boot TOP_NAME=${TOP_NAME}_${SW_CFG}
	make hex-irom TOP_NAME=${TOP_NAME}_${SW_CFG}
	make elf-lst TOP_NAME=${TOP_NAME}_${SW_CFG}

lib-herd: build-dir
	make -C ${LIB_HERD_PATH} all
	cp ${LIB_HERD_PATH}/lib/${BOARD_CFG}/${HW_CFG}/lib-herd.a ${LIB_DIR}

elf: lib-herd
	${CC} ${CFLAGS} -c ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/start.S -o ${OBJ_DIR}/start.o
	${CC} ${CFLAGS} -c ${LIB_HERD_PATH}/src/boards/${BOARD_CFG}/init.c -o ${OBJ_DIR}/init.o
#	${CC} ${CFLAGS} -c src/main/init.c -o ${OBJ_DIR}/init.o
	${CC} ${CFLAGS} -c src/main/main.c -o ${OBJ_DIR}/main.o
	${LD} ${LDFLAGS} ${OBJ_DIR}/*.o -o ${ELF_DIR}/${TOP_NAME}_${SW_CFG}.elf ${LDLIB}

build-dir:
	mkdir -p ${LIB_DIR}
	mkdir -p ${OBJ_DIR}
	mkdir -p ${ELF_DIR}
	mkdir -p ${HEX_DIR}
	mkdir -p ${LST_DIR}

clean:
	make -C ${LIB_HERD_PATH} clean
	rm -rf ${LIB_DIR}
	rm -rf ${OBJ_DIR}
	rm -rf ${ELF_DIR}
	rm -rf ${HEX_DIR}
	rm -rf ${LST_DIR}

clean-all:
	make -C ${LIB_HERD_PATH} clean-all
	rm -rf lib/
	rm -rf obj/
	rm -rf elf/
	rm -rf hex/
	rm -rf lst/
