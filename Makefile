PRJ_PATH = $(shell pwd)
TOP_NAME = bare

TOOLCHAIN = ${HERD_TOOLCHAIN}
BOARD_CFG = SIM
HW_CFG = WAESP32AU1V010
HART_NUM = 0
SW_CFG = 0

LIB_PATH = ${PRJ_PATH}/lib/${HW_CFG}/${HART_NUM}/${BOARD_CFG}
OBJ_PATH = ${PRJ_PATH}/obj/${HW_CFG}/${HART_NUM}/${BOARD_CFG}
ELF_PATH = ${PRJ_PATH}/elf/${HW_CFG}/${HART_NUM}/${BOARD_CFG}
HEX_PATH = ${PRJ_PATH}/hex/${HW_CFG}/${HART_NUM}/${BOARD_CFG}
LST_PATH = ${PRJ_PATH}/lst/${HW_CFG}/${HART_NUM}/${BOARD_CFG}

HAL_PATH = ../HAL
HAL_INCLUDE += -I${HAL_PATH}/src/hw/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/
HAL_INCLUDE += -I${HAL_PATH}/src/

CC = ${TOOLCHAIN}-gcc
AR = ${TOOLCHAIN}-ar
LD = ${TOOLCHAIN}-gcc
CFLAGS = -O3 -nostartfiles -fstrict-volatile-bitfields -ffunction-sections -fdata-sections 
CFLAGS += -Woverflow
CFLAGS += -DHW_${HW_CFG} -DBOARD_${BOARD_CFG} ${HAL_INCLUDE}
LDFLAGS = -nostartfiles -T ${HAL_PATH}/src/hw/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/script.ld -L${LIB_PATH}
LDLIB = -l:HAL.a
ELF2HEX = ${HERD_SCRIPTS}/elf2hex.py

export PRJ_PATH TOOLCHAIN BOARD_CFG HW_CFG HART_NUM CC AR CFLAGS ELF2HEX

include ${HAL_PATH}/src/hw/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/Makefile

all: elf
	make hex TOP_NAME=${TOP_NAME}_${SW_CFG}
	make elf-lst TOP_NAME=${TOP_NAME}_${SW_CFG}

HAL: build-dir
	make -C ${HAL_PATH} all
	cp ${HAL_PATH}/lib/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/HAL.a ${LIB_PATH}

elf: HAL
	${CC} ${CFLAGS} -c ${HAL_PATH}/src/hw/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/start.S -o ${OBJ_PATH}/start.o
	${CC} ${CFLAGS} -c ${HAL_PATH}/src/hw/${HW_CFG}/${HART_NUM}/${BOARD_CFG}/init.c -o ${OBJ_PATH}/init.o
	${CC} ${CFLAGS} -c src/main/func.c -o ${OBJ_PATH}/func.o
	${CC} ${CFLAGS} -c src/main/main.c -o ${OBJ_PATH}/main.o
	${LD} ${LDFLAGS} ${OBJ_PATH}/*.o -o ${ELF_PATH}/${TOP_NAME}_${SW_CFG}.elf ${LDLIB}

build-dir:
	mkdir -p ${LIB_PATH}
	mkdir -p ${OBJ_PATH}
	mkdir -p ${ELF_PATH}
	mkdir -p ${HEX_PATH}
	mkdir -p ${LST_PATH}

clean:
	make -C ${HAL_PATH} clean
	rm -rf ${LIB_PATH}
	rm -rf ${OBJ_PATH}
	rm -rf ${ELF_PATH}
	rm -rf ${HEX_PATH}
	rm -rf ${LST_PATH}

clean-all:
	make -C ${HAL_PATH} clean-all
	rm -rf lib/
	rm -rf obj/
	rm -rf elf/
	rm -rf hex/
	rm -rf lst/
