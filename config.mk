SRC_DIR := $(abspath src)
SHADER_DIR := $(abspath shader)
INCLUDE_DIR := $(abspath include)
BUILD_DIR := $(abspath .build)

GLOBE_ELF := $(BUILD_DIR)/globe.elf

CXX := g++
CXX_FLAGS := -std=c++23 -g -O2 -march=native -Wall -Wextra -I$(SRC_DIR) -I$(INCLUDE_DIR)

CC := gcc
CC_FLAGS := -std=c23 -g -O2 -march=native -Wall -Wextra -I$(SRC_DIR) -I$(INCLUDE_DIR)

LDFLAGS := -lSDL3 -lGL