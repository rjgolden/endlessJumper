#**************************************************************************************************
# Raylib C++ Game Makefile
# Windows / PowerShell / MinGW / w64devkit
#**************************************************************************************************

# Always run recipes with cmd.exe, so the Windows commands below work from any terminal
SHELL := cmd.exe

# Project configuration
PROJECT_NAME = Game
RAYLIB_PATH = C:/raylib/raylib
COMPILER_PATH = C:/raylib/w64devkit/bin

# Compiler
CXX = $(COMPILER_PATH)/g++.exe
CXX = C:/raylib/w64devkit/bin/g++.exe
LD = C:/raylib/w64devkit/bin/ld.exe

# Build configuration
BUILD_MODE ?= RELEASE

# Parallel compilation
JOBS ?= 4

# Directories
SRC_DIR = src
BUILD_DIR = build/$(BUILD_MODE)
OBJ_DIR = $(BUILD_DIR)/obj

# Automatically discover source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)

# Generate object file paths
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

# Generate dependency file paths
DEPS = $(OBJECTS:.o=.d)

# Executable
ifeq ($(BUILD_MODE),DEBUG)
    TARGET = debug.exe
else
    TARGET = release.exe
endif

# Raylib configuration
INCLUDE_PATHS = -I$(RAYLIB_PATH)/src -I$(RAYLIB_PATH)/src/external

LDFLAGS = -L$(RAYLIB_PATH)/src
LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm

# Common compiler flags
CXXFLAGS = -std=c++20 -Wall -Wno-missing-braces
CXXFLAGS += -fno-omit-frame-pointer
CXXFLAGS += $(INCLUDE_PATHS)
CXXFLAGS += -DPLATFORM_DESKTOP

# Build modes
ifeq ($(BUILD_MODE),DEBUG)
    CXXFLAGS += -g -O0 -Wall
    LDFLAGS += -mconsole
else
    CXXFLAGS += -O2
    LDFLAGS += -s -mwindows
endif

# Default target
.DEFAULT_GOAL := all

.PHONY: all clean debug release

all: $(TARGET)

# Link executable
$(TARGET): $(OBJECTS)
	$(CXX) -B"C:/raylib/w64devkit/bin/" $(OBJECTS) -o $@ $(LDFLAGS) $(LDLIBS)

# Compile C++ source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir "$(subst /,\,$(OBJ_DIR))" 2>nul || exit 0
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Include generated header dependencies
-include $(DEPS)

# Debug build
debug:
	$(MAKE) BUILD_MODE=DEBUG JOBS=$(JOBS) -j$(JOBS)

# Release build
release:
	$(MAKE) BUILD_MODE=RELEASE JOBS=$(JOBS) -j$(JOBS)

# Clean generated files
clean:
	@if exist build rmdir /s /q build
	@if exist debug.exe del /q debug.exe
	@if exist release.exe del /q release.exe
	@echo Build files cleaned.