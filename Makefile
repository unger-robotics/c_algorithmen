# ju -- 2026 -- Makefile (GNU Make ab 3.81)
CC       := cc
CXX      := c++
WARN     := -Wall -Wextra -Wno-missing-field-initializers
CFLAGS   := $(WARN) -std=c17 -O0 -g -Ilib
CXXFLAGS := $(WARN) -std=c++17 -O0 -g -Ilib
LDLIBS   := -lm
BUILD    := build
OBJ      := $(BUILD)/obj
LIB_C    := lib/trace.c lib/meineFkt.c lib/route.c
SRCS_C   := $(sort $(shell find src -name '*.c'))
SRCS_CPP := $(sort $(shell find src -name '*.cpp'))
BIN_C    := $(patsubst src/%.c,$(BUILD)/%,$(SRCS_C))
BIN_CPP  := $(patsubst src/%.cpp,$(BUILD)/%,$(SRCS_CPP))
TEST_SRC := $(wildcard tests/unit/*.c)
TEST_BIN := $(patsubst tests/unit/%.c,$(BUILD)/tests/%,$(TEST_SRC))
LIB_OBJ  := $(patsubst %.c,$(OBJ)/%.o,$(LIB_C))
OBJECTS  := $(patsubst %.c,$(OBJ)/%.o,$(SRCS_C) $(TEST_SRC)) \
            $(patsubst %.cpp,$(OBJ)/%.o,$(SRCS_CPP)) $(LIB_OBJ)

all: $(BIN_C) $(BIN_CPP)

# Eine Abhängigkeitsdatei pro Quelle erfasst auch indirekt verwendete Header.
-include $(OBJECTS:.o=.d)

$(OBJ)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SAN) -MMD -MP -c $< -o $@

$(OBJ)/%.o: %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(SAN) -MMD -MP -c $< -o $@

# Aus dem Archiv werden nur tatsächlich benötigte Module gelinkt.
$(BUILD)/liblernen.a: $(LIB_OBJ)
	$(AR) rcs $@ $^

$(BIN_C): $(BUILD)/%: $(OBJ)/src/%.o $(BUILD)/liblernen.a
	@mkdir -p $(dir $@)
	$(CC) $(SAN) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(BIN_CPP): $(BUILD)/%: $(OBJ)/src/%.o
	@mkdir -p $(dir $@)
	$(CXX) $(SAN) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(TEST_BIN): $(BUILD)/tests/%: $(OBJ)/tests/unit/%.o $(BUILD)/liblernen.a
	@mkdir -p $(dir $@)
	$(CC) $(SAN) $(LDFLAGS) -o $@ $^ $(LDLIBS)

run: $(BUILD)/$(NAME)
	@./$(BUILD)/$(NAME) $(ARGS)

trace: $(BUILD)/$(NAME)
	@test -n "$(OUT)" && grep -q 'trace_begin(' "src/$(NAME).c" || \
	  { echo "NAME mit Trace-Unterstützung und OUT angeben." >&2; exit 1; }
	@./$(BUILD)/$(NAME) --trace "$(OUT)"
	@echo "Trace -> $(OUT)"

debug:
	@sh tools/debug.sh "$(NAME)" $(ARGS)

traces: all
	@BUILD="$(BUILD)" sh tools/gen-traces.sh

web:
	@echo "Web-Player:  http://localhost:8000/web/"
	@python3 -m http.server 8000

test: $(TEST_BIN) $(BUILD)/grundlagen/eingabe-user-pruefen \
      $(BUILD)/grundlagen/eingabe-user-pruefen-v02 $(BUILD)/algorithmen/graphen/dijkstra
	@set -e; for t in $(TEST_BIN); do "$$t"; done
	@python3 tests/cli/check_cli.py "$(BUILD)"

memcheck:
	@sh tools/check-memory.sh

clean:
	rm -rf build

.PHONY: all run trace traces web debug test memcheck clean
