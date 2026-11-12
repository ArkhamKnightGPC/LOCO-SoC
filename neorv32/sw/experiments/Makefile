# Default algorithm choice if none specified on command line
ALGO ?= SLHDSA

# CROSS PARAMETERS
VARIANT  = -DRSDPG
CATEGORY = -DCATEGORY_1
OPTIM    = -DSPEED
NOTREES  = -DNO_TREES
SKIP_ASSERT = -DSKIP_ASSERT

# SLHDSA PARAMETERS


############################################

# Override default CPU ISA
MARCH = rv32i_zicsr_zifencei
# Override default optimization goal
EFFORT = -Os
# Add extended debug symbols
USER_FLAGS += -ggdb -gdwarf-3

#####################################################
# Processor IMEM size
USER_FLAGS += -Wl,--defsym,__neorv32_rom_size=128k
USER_FLAGS += -Wl,--defsym,__neorv32_rom_base=0x00000000
# Processor DMEM size
USER_FLAGS += -Wl,--defsym,__neorv32_ram_size=256k
USER_FLAGS += -Wl,--defsym,__neorv32_ram_base=0x80000000
# Maximum heap size
USER_FLAGS += -Wl,--defsym,__neorv32_heap_size=64k
#####################################################

ROOT_DIR ?= ..

# Common Sources & Includes
APP_SRC += main.c
APP_SRC += $(wildcard lib/*.c)
APP_SRC += $(wildcard $(ROOT_DIR)/lib/source/*.c)

APP_INC += -w -I. -I./include
APP_INC += -I$(ROOT_DIR)/lib/include
APP_INC += -I$(ROOT_DIR)/common

# Size & Dead-Code Elimination Flags
USER_FLAGS += -ffunction-sections -fdata-sections
USER_FLAGS += -Wl,--gc-sections
USER_FLAGS += -flto
USER_FLAGS += -fno-unwind-tables -fno-asynchronous-unwind-tables -fomit-frame-pointer
#USER_FLAGS += -fno-schedule-insns -fno-schedule-insns2 -fno-strict-aliasing -fno-inline

# Conditional Configuration based on ALGO
ifeq ($(ALGO), SLHDSA)
    USER_FLAGS += -DUSE_SLHDSA
    APP_SRC    += $(wildcard $(ROOT_DIR)/SLHDSA/*.c)
    APP_INC    += -I$(ROOT_DIR)/SLHDSA/
else ifeq ($(ALGO), CROSS)
    USER_FLAGS += -DUSE_CROSS $(VARIANT) $(CATEGORY) $(OPTIM) $(NOTREES) $(SKIP_ASSERT)
    APP_SRC    += $(wildcard $(ROOT_DIR)/CROSS/lib/*.c)
    APP_INC    += -I$(ROOT_DIR)/CROSS/include
else
    $(error use "ALGO=SLHDSA" or "ALGO=CROSS")
endif

# Set path to NEORV32 root directory
NEORV32_HOME ?= ../../
# Include the main NEORV32 makefile
include $(NEORV32_HOME)/sw/common/common.mk