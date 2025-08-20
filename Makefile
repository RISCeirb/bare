PRJ_PATH = $(shell pwd)

TOOLCHAIN = ${HERD_TOOLCHAIN}
HW_DES = WAESP32AU1V010
HW_NUM = 0
HW_SYS = SIM
SW_NAME = bare
SW_NUM = 0

HW_PATH = ${HW_DES}/${HW_NUM}/${HW_SYS}
LIB_PATH = ${PRJ_PATH}/lib/${HW_PATH}
OBJ_PATH = ${PRJ_PATH}/obj/${HW_PATH}
ELF_PATH = ${PRJ_PATH}/elf/${HW_PATH}
HEX_PATH = ${PRJ_PATH}/hex/${HW_PATH}
LST_PATH = ${PRJ_PATH}/lst/${HW_PATH}

HAL_PATH = ${PRJ_PATH}/../HAL
HAL_INCLUDE += -I${HAL_PATH}/src/hw/${HW_PATH}/
HAL_INCLUDE += -I${HAL_PATH}/src/

CC = ${TOOLCHAIN}-gcc
AR = ${TOOLCHAIN}-ar
LD = ${TOOLCHAIN}-gcc
CFLAGS = -O3 -nostartfiles -fstrict-volatile-bitfields -ffunction-sections -fdata-sections 
CFLAGS += -Woverflow
CFLAGS += ${HAL_INCLUDE}
LDFLAGS = -nostartfiles -T ${HAL_PATH}/src/hw/${HW_PATH}/script.ld -L${LIB_PATH}
LDLIB = -l:HAL.a
ELF2HEX = ${HERD_SCRIPTS}/elf2hex.py

export PRJ_PATH TOOLCHAIN HW_DES HW_NUM HW_SYS CC AR CFLAGS ELF2HEX

include ${HAL_PATH}/src/hw/${HW_PATH}/Makefile

bare: elf
	make hex SW_NAME=${SW_NAME}_${SW_NUM}
	make elf-lst SW_NAME=${SW_NAME}_${SW_NUM}

HAL: build-dir
	make -C ${HAL_PATH} all
	cp ${HAL_PATH}/lib/${HW_PATH}/HAL.a ${LIB_PATH}

elf: HAL
	${CC} ${CFLAGS} -D_LANG_S_ -c ${HAL_PATH}/src/hw/${HW_PATH}/start.S -o ${OBJ_PATH}/start.o
	${CC} ${CFLAGS} -fno-builtin -D_LANG_C_ -c ${HAL_PATH}/src/hw/${HW_PATH}/init.c -o ${OBJ_PATH}/init.o
	${CC} ${CFLAGS} -D_LANG_C_ -c src/main/func.c -o ${OBJ_PATH}/func.o
	${CC} ${CFLAGS} -D_LANG_C_ -c src/main/main.c -o ${OBJ_PATH}/main.o
	${LD} ${LDFLAGS} ${OBJ_PATH}/*.o -o ${ELF_PATH}/${SW_NAME}_${SW_NUM}.elf ${LDLIB}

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
