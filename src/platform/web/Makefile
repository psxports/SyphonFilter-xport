PROJECT_ROOT := ../../..
SHORT_NAME := SF
FULL_NAME := Syphon Filter
LEGACY_MOVIE_SOURCES := $(addprefix $(PROJECT_ROOT)/src/,game_batch100.c game_batch101.c game_batch102.c game_batch112.c game_batch113.c game_batch115.c game_batch116.c game_batch117.c game_batch118.c game_batch122.c game_batch123.c game_batch77.c game_batch83.c game_batch84.c game_batch85.c game_batch86.c game_batch87.c game_batch90.c game_batch91.c game_batch92.c game_batch93.c game_batch94.c game_batch96.c game_batch97.c game_batch98.c game_batch99.c)
APP_SOURCES := $(filter-out $(LEGACY_MOVIE_SOURCES) $(PROJECT_ROOT)/src/game_batch38.c $(PROJECT_ROOT)/src/game_link_stubs.c,$(wildcard $(PROJECT_ROOT)/src/*.c))
APP_SOURCES += ../../../../xport/src/psx_ss.c
APP_EXCLUDE_SOURCES := $(abspath ../../../../xport/src/psx.c)
APP_DEFINES := -DMDEC_CUSTOM=1 -DXPORT_GPU_DISP_ENV_PSYQ43=1 -DFIELD_RATE=60
APP_DEFINES += -DWND_WIDTH=960 -DWND_HEIGHT=720 -D'WND_TITLE="Syphon Filter (xport)"'
WEB_EXCLUDE_FILES := DATA/*.DUM DATA/XA/INGAME.XA DATA/FOG/LOG.BAK
ifeq ($(CONFIG),Debug)
APP_LINK_FLAGS += -sEXPORTED_FUNCTIONS=_main,_r_u32,_setenv
endif
include ../../../../xport/src/platform/web/Makefile
