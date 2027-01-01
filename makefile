# ==============================================================================
# Emscripten SDL3 Makefile
# ==============================================================================

CC = emcc
PROJECT_NAME = sdl3game
TARGET = index.html
BUILD_DIR = build

# C-Standard and Include-Pfad for own headers (-Iinclude)
CFLAGS = -std=c23 -Iinclude -Wall -Wextra

# Build-Type (Standard: Release. Can be changed with: make BUILD_TYPE=Debug)
BUILD_TYPE ?= Release

# Source files
SRC_FILES = src/main.c \
			src/misc/log.c \
            src/misc/button.c \
            src/misc/layout.c \
            src/misc/texture.c \
            src/misc/blend_mode.c \
            src/misc/global.c \
            src/field/field.c \
            src/field/field_neighbor.c \
            src/field/field_corners.c \
            src/field/field_from_pixel.c \
            src/screen/screen_manager.c \
            src/screen/screen_start.c \
			src/screen/screen_game.c \
            src/drawable/drawable.c \
            src/drawable/camera.c \
            src/drawable/background.c \
            src/drawable/stars.c \
            src/drawable/hexagons.c \
            src/drawable/spaceship.c \
            src/drawable/highlight.c \
            src/drawable/ui_background.c \
            src/game/game_state.c \
            src/sprite/sprite.c \
            src/sprite/pose.c \
            src/move/move_direction.c \
            src/move/move_rotate.c \
            src/move/move_seq.c \
            src/turn_phase/turn_phase.c \
            src/turn_phase/tp_moving.c \
            src/turn_phase/tp_shooting.c \
            src/turn_phase/mv_arrow.c \
            src/turn_phase/ui_move.c \
            src/turn_phase/ui_targeting.c \

# ------------------------------------------------------------------------------
# WebAssembly & SDL3 Linker-Flags
# ------------------------------------------------------------------------------
WASM_FLAGS = -sUSE_SDL=3 \
             -sEXPORTED_FUNCTIONS="['_main']" \
             -sALLOW_MEMORY_GROWTH=1 \
             -sALLOW_TABLE_GROWTH=1 \
             -sUSE_WEBGL2=1 #\
#             --shell-file src/shell.html

# Build-Type specific flags (optimizations vs. debugging)
ifeq ($(BUILD_TYPE), Release)
    CFLAGS += -O3
    WASM_FLAGS += -O3 -sMINIFY_HTML=1 -DSDL_ASSERT_LEVEL=0

else ifeq ($(BUILD_TYPE), Mem)
    CFLAGS += -g -O0
    WASM_FLAGS += -g -O0 -sASSERTIONS=2 -sSAFE_HEAP=0
    WASM_FLAGS += -sWASM=0
    WASM_FLAGS += -fsanitize=address
    #    WASM_FLAGS += -fsanitize=undefined

else
    CFLAGS += -g -O0 -gsource-map
    WASM_FLAGS += -g -O0 -gsource-map -sASSERTIONS=2 -sSAFE_HEAP=1
endif

# ------------------------------------------------------------------------------
# Include resources (Assets)
# ------------------------------------------------------------------------------
ASSET_DIR = assets
ifneq ($(wildcard $(ASSET_DIR)/.),)
    WASM_FLAGS += --preload-file $(ASSET_DIR)@/assets
endif

# ==============================================================================
# Build-rules
# ==============================================================================

all: $(TARGET)

$(TARGET): $(SRC_FILES)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_FILES) $(WASM_FLAGS) -o $(BUILD_DIR)/$(TARGET)
	@echo "Build finished: $(BUILD_DIR)/$(TARGET) ($(BUILD_TYPE)-Modus)"

clean:
	rm -rf $(BUILD_DIR)
	@echo "Build cleanup."

# Start web server for the file
run:
	emrun --port 8080 --no_browser $(BUILD_DIR)/$(TARGET) 

.PHONY: all clean run
