include config.mk

.PHONY: build clean run perf

SRC := $(shell find $(SRC_DIR) -type f -name '*.cpp')
OBJ := $(patsubst $(SRC_DIR)/%,$(BUILD_DIR)/%.o,$(SRC)) $(BUILD_DIR)/glad/glad.c.o
DEP := $(patsubst $(SRC_DIR)/%,$(BUILD_DIR)/%.d,$(SRC)) $(BUILD_DIR)/glad/glad.c.d

-include $(DEP)

build: $(GLOBE_ELF)

$(GLOBE_ELF): $(OBJ)
	@mkdir -p $(dir $@)
	@$(CXX) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.cpp.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXX_FLAGS) -MMD -MP -c $< -o $@

# Compile glad.c
$(BUILD_DIR)/glad/glad.c.o: $(INCLUDE_DIR)/glad/glad.c
	@mkdir -p $(dir $@)
	@$(CC) $(CC_FLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

clean:
	@if [ -d "$(BUILD_DIR)" ]; then rm -rf -- "$(BUILD_DIR)"; fi

run:
	@$(GLOBE_ELF)

perf:
	@sudo perf record -g --call-graph dwarf -o $(BUILD_DIR)/perf.data $(GLOBE_ELF)
	@sudo perf report -i $(BUILD_DIR)/perf.data
	@sudo rm $(BUILD_DIR)/perf.data