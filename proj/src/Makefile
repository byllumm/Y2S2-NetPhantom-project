PROG=proj

.PATH: ${.CURDIR}/io_devices/
.PATH: ${.CURDIR}/io_devices/keyboard_mouse
.PATH: ${.CURDIR}/io_devices/rtc
.PATH: ${.CURDIR}/io_devices/timer
.PATH: ${.CURDIR}/io_devices/videocard
.PATH: ${.CURDIR}/game_state
.PATH: ${.CURDIR}/view

# source code files to be compiled
SRCS = main.c view.c sprite.c timer.c graphics.c mouse.c keyboard.c KBC.c utils.c game_state.c menu.c game.c game_utils.c rtc.c

# Flags de compilação
CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2

# Dependências
DPADD += ${LIBLCF}
LDADD += -Wall -llcf -lxpm -llm
.include <minix.lcom.mk>