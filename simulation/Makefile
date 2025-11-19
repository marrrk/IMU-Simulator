# tool macros
CC ?= gcc
CFLAGS := -Wall

# path macros
BIN_PATH := bin
OBJ_PATH := obj
SRC_PATH := src

# compile macros
TARGET_NAME := test.bin
TARGET := $(BIN_PATH)/$(TARGET_NAME)

ifeq ($(CC), arm-none-eabi-gcc)
	CFLAGS += -DCC_NAME=\"$(CC)\"
	LDFLAGS += -nostdlib -lgcc -Wl,-Map=bin/test.map
	SRC = $(SRC_PATH)/main.c $(SRC_PATH)/data_processing.c
	OBJ := $(OBJ_PATH)/main.o $(OBJ_PATH)/data_processing.o
	
else
	LDFLAGS += -lm
	SRC := $(foreach x, $(SRC_PATH), $(wildcard $(addprefix $(x)/*,.c*)))
	OBJ := $(addprefix $(OBJ_PATH)/, $(addsuffix .o, $(notdir $(basename $(SRC)))))
endif


COBJFLAGS := $(CFLAGS) -c


# clean files list
DISTCLEAN_LIST := $(OBJ) 
CLEAN_LIST := $(TARGET) \
			  $(DISTCLEAN_LIST)

# default rule
default: makedir all

# non-phony targets
$(TARGET): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDFLAGS)

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c*
	$(CC) $(COBJFLAGS) -o $@ $<


# phony rules
.PHONY: makedir all debug clean distclean
run: makedir
	@./$(TARGET)

makedir:
	@mkdir -p $(BIN_PATH) $(OBJ_PATH)

all: $(TARGET)

size:
	@arm-none-eabi-size $(TARGET)

clean:
	@echo CLEAN $(CLEAN_LIST)
	@rm -f $(CLEAN_LIST)
	@rm -rf $(BIN_PATH) $(OBJ_PATH)

distclean:
	@echo CLEAN $(DISTCLEAN_LIST)
	@rm -f $(DISTCLEAN_LIST)