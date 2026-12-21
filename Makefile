CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -g -O0 \
         -I. \
         -Ilib \
         -Ilib/buffer \
         -Ilib/json \
         -Ilib/da \
         $(shell pkg-config --cflags raylib)

CFLAGS += -DPROJECT_ROOT=\"$(CURDIR)\"

LDFLAGS = $(shell pkg-config --libs raylib) -lm

# CFLAGS += -fsanitize=address -fno-omit-frame-pointer -g
# LDFLAGS += -fsanitize=address

BUILD = build
TARGET = $(BUILD)/game
COMPILE_COMMANDS = $(BUILD)/compile_commands.json
TEMP_COMPILE_COMMANDS = compile_commands.json

SOURCES = $(shell find src lib -type f -name '*.c')
OBJECTS = $(patsubst %.c,$(BUILD)/%.o,$(SOURCES))

# Default target
all: compile_commands

# Actual build
all-build: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Generate compilation database
compile_commands:
	bear --output $(TEMP_COMPILE_COMMANDS) -- make clean all-build
	@mkdir -p $(BUILD)
	mv $(TEMP_COMPILE_COMMANDS) $(COMPILE_COMMANDS)

clean:
	rm -rf $(BUILD) $(TEMP_COMPILE_COMMANDS)

run: all
	./$(TARGET)

.PHONY: all all-build compile_commands clean run

ASSETS_DIR = assets
SVG_FILES = $(shell find $(ASSETS_DIR) -type f -name '*.svg')
PNG_FILES = $(SVG_FILES:.svg=.png)

assets: $(PNG_FILES)


%.png: %.svg
	magick -background none -density 300 $< \
	        -resize '512x512>' $@
