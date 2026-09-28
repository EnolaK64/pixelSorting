TARGET_EXEC ?= main

BUILD_DIR ?= ./build
TARGET_DIR ?= .
SRC_DIRS ?= ./src

CC = gcc

SRCS := $(shell find $(SRC_DIRS) -name "*.c")
OBJS := $(SRCS:%=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

INC_DIRS := $(shell find $(SRC_DIRS) -type d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

CFLAGS ?= $(INC_FLAGS) -std=c23 -MMD -MP -O3 -Wall -Wextra -Wunused-variable -Wno-unused-parameter -g
LDFLAGS ?= -L ./ -lraylib -lm -lX11 -lpthread -lc -lncursesw 

$(TARGET_DIR)/$(TARGET_EXEC): $(OBJS)
	$(MKDIR_P) $(dir $@)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.c.o: %.c
	$(MKDIR_P) $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean

clean:
	$(RM) -r $(BUILD_DIR) $(TARGET_DIR)

-include $(DEPS)

MKDIR_P ?= mkdir -p

valgrind:
	make
	valgrind --leak-check=full -s ./main