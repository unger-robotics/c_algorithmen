# ju -- 2026 -- Makefile (GNU Make ab 3.81)
CC       := cc
CXX      := c++
# Archive aus dem ar der GNU Binutils (Homebrew) lehnt der Linker auf dem Mac ab.
ifeq ($(shell uname -s),Darwin)
AR       := /usr/bin/ar
endif
WARN     := -Wall -Wextra -Wno-missing-field-initializers
CFLAGS   := $(WARN) -std=c17 -O0 -g -Ilib
CXXFLAGS := $(WARN) -std=c++17 -O0 -g -Ilib
LDLIBS   := -lm
BUILD    := build
OBJ      := $(BUILD)/obj
LIB_C    := lib/trace.c lib/meineFkt.c lib/route.c lib/can01.c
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
	@echo "Web-Player unter http://127.0.0.1:8000/"
	@python3 -m http.server 8000 --bind 127.0.0.1 --directory web

test: $(TEST_BIN) $(BUILD)/grundlagen/eingabe-user-pruefen \
      $(BUILD)/grundlagen/eingabe-user-pruefen-v02 $(BUILD)/algorithmen/graphen/dijkstra
	@set -e; for t in $(TEST_BIN); do "$$t"; done
	@python3 tests/cli/check_cli.py "$(BUILD)"

memcheck:
	@sh tools/check-memory.sh

clean:
	rm -rf build

.PHONY: all run trace traces web debug test memcheck clean

# clang-tidy ist bei Homebrew LLVM üblicherweise nicht im Suchpfad.
TIDY ?= $(or $(shell command -v clang-tidy),$(firstword $(wildcard /opt/homebrew/opt/llvm/bin/clang-tidy /usr/local/opt/llvm/bin/clang-tidy)),clang-tidy)
ifeq ($(shell uname -s),Darwin)
SDK := -isysroot "$(shell xcrun --show-sdk-path)"
endif
NAMES := --quiet --config-file=tests/konventionen/namen.yaml
DOC_OUT := $(BUILD)/doku

konventionen: konventionen-c konventionen-cpp konventionen-python

konventionen-c: doku
	@$(TIDY) $(NAMES) $(LIB_C) $(SRCS_C) $(TEST_SRC) -- -std=c17 -Ilib $(SDK)

konventionen-cpp:
	@$(TIDY) $(NAMES) $(SRCS_CPP) -- -std=c++17 -Ilib $(SDK)

konventionen-python:
	@ruff check --no-cache tools tests/cli

doku:
	@mkdir -p "$(DOC_OUT)"
	@DOC_OUT="$(DOC_OUT)" doxygen tests/konventionen/Doxyfile
	@python3 tools/check-docs.py "$(DOC_OUT)"

.PHONY: konventionen konventionen-c konventionen-cpp konventionen-python doku

# Die druckbaren Handbücher sind unabhängig vom C-Build und von Doxygen.
SCHREIBEN_MD_PDF ?= $(firstword $(wildcard ../schreiben_md_pdf ../schreiben_md_pdf_github ../../latex/schreiben_md_pdf_github))
handbuecher:
	@sh tools/handbuecher.sh "$(SCHREIBEN_MD_PDF)"

# Nur die zwei geprüften Ausgaben gelangen in den versionierten Webordner.
HANDBUCH_DATEIEN := docs/Anwenderdoku.md docs/Entwicklerdoku.md tools/handbuecher.sh \
  docs/bilder/player-bubblesort.png docs/bilder/player-can01.png docs/bilder/player-amr.png \
  web/pdf/anwenderhandbuch.pdf web/pdf/entwicklerhandbuch.pdf

handbuecher-web: handbuecher
	@mkdir -p web/pdf
	@cp output/pdf/Anwenderdoku.pdf web/pdf/anwenderhandbuch.pdf
	@cp output/pdf/Entwicklerdoku.pdf web/pdf/entwicklerhandbuch.pdf
	@shasum -a 256 $(HANDBUCH_DATEIEN) > docs/handbuecher.sha256
	@echo "Webausgaben und Prüfsummen aktualisiert. Bitte Seiten und Links prüfen."

check-handbuecher:
	@shasum -a 256 $(HANDBUCH_DATEIEN) | cmp -s - docs/handbuecher.sha256 || { \
	  echo "Handbuchquellen oder PDFs weichen ab. Mit make handbuecher-web neu setzen und prüfen." >&2; exit 1; }

.PHONY: handbuecher handbuecher-web check-handbuecher

check: all test konventionen check-handbuecher
	@sh tools/check-hygiene.sh
	@sh tools/check-golden.sh
	@sh tools/gen-traces.sh
	@python3 tools/check-traces.py

.PHONY: check

CAN_DEMO := $(BUILD)/anwendungen/fahrzeugtechnik/can01_demo
AMR_DEMO := $(BUILD)/anwendungen/robotik/amr_route_demo

lernen: $(BUILD)/tests/test_can01 $(BUILD)/tests/test_route $(CAN_DEMO) $(AMR_DEMO)
	@$(BUILD)/tests/test_can01
	@$(BUILD)/tests/test_route
	@$(CAN_DEMO)
	@$(AMR_DEMO)

.PHONY: lernen
