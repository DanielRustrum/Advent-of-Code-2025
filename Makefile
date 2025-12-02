# Compiler configuration
CXX       := g++
CXXFLAGS  := -std=c++23 -O2 -Wall -Wextra -pedantic -Iutils
BUILD_DIR := bin

# Utils configuration
UTILS_DIR  := utils
UTILS_SRC  := $(wildcard $(UTILS_DIR)/*.cpp)
UTILS_OBJS := $(patsubst $(UTILS_DIR)/%.cpp,$(BUILD_DIR)/utils_%.o,$(UTILS_SRC))

.PHONY: all help build run day utils clean

all: help

help:
	@echo "Usage:"
	@echo "  make run day=1 part=1   # build and run day1/p1.cpp"
	@echo "  make build day=1 part=1 # just build bin/day1_p1"
	@echo "  make day day=1          # run both parts for a day"
	@echo "  make clean              # remove built binaries"

# Ensure the build directory exists
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile utils/*.cpp -> bin/utils_*.o
$(BUILD_DIR)/utils_%.o: $(UTILS_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Convenience: build all utils
utils: $(UTILS_OBJS)

# Build a specific day/part:
#   make build day=1 part=1
build: $(BUILD_DIR)
	@if [ -z "$(day)" ] || [ -z "$(part)" ]; then \
		echo "Usage: make build day=1 part=1"; \
		exit 1; \
	fi; \
	src="day$(day)/p$(part).cpp"; \
	out="$(BUILD_DIR)/day$(day)_p$(part)"; \
	if [ ! -f "$$src" ]; then \
		echo "Source file not found: $$src"; \
		exit 1; \
	fi; \
	echo "Compiling $$src -> $$out"; \
	$(MAKE) utils >/dev/null; \
	$(CXX) $(CXXFLAGS) $$src $(UTILS_OBJS) -o $$out

# Build *and run* a specific day/part:
#   make run day=1 part=1
run:
	@if [ -z "$(day)" ] || [ -z "$(part)" ]; then \
		echo "Usage: make run day=1 part=1"; \
		exit 1; \
	fi; \
	out="$(BUILD_DIR)/day$(day)_p$(part)"; \
	if [ ! -x "$$out" ]; then \
		$(MAKE) build day=$(day) part=$(part); \
	fi; \
	echo "Running $$out"; \
	"$$out"

# Run both parts for a day:
#   make day day=3
day:
	@if [ -z "$(day)" ]; then \
		echo "Usage: make day day=3"; \
		exit 1; \
	fi; \
	$(MAKE) run day=$(day) part=1; \
	$(MAKE) run day=$(day) part=2

# Clean binaries
clean:
	rm -rf $(BUILD_DIR)
