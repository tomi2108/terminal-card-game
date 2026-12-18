CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -g -O0 \
         -I. \
         -Ilib \
         -Ilib/buffer \
         -Ilib/json \
         -Ilib/da \
         $(shell pkg-config --cflags raylib)

CFLAGS += -DPROJECT_ROOT=\"$(CURDIR)\"

LDFLAGS = $(shell pkg-config --libs raylib)

# CFLAGS += -fsanitize=address -fno-omit-frame-pointer -g
# LDFLAGS += -fsanitize=address

BUILD = build
TARGET = $(BUILD)/game

SOURCES = $(shell find src lib -type f -name '*.c')
OBJECTS = $(patsubst %.c,$(BUILD)/%.o,$(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

run: all
	./$(TARGET)

.PHONY: all clean run

compile_commands.json:
	bear -- make clean all

.PHONY: compile_commands
compile_commands: compile_commands.json
