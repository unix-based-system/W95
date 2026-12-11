CC = gcc
EMCC ?= emcc
CFLAGS ?= -O2
WARN = -Wall -Wextra -Wpedantic
C99 = -std=c99 $(WARN)
BUILD ?= build
GLFW_CFLAGS = $(shell pkg-config --cflags glfw3 gl)
GLFW_LIBS = $(shell pkg-config --libs glfw3 gl)
DEMO_SOURCES = demo.c $(wildcard demo_*.h) w95.h
WEB_DIR = $(BUILD)/web
WEB_FILES = $(addprefix $(WEB_DIR)/,index.html index.js index.wasm LICENSE.txt font-license.md)
WEB_FLAGS = -sUSE_GLFW=3 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=1MB -sENVIRONMENT=web

.PHONY: all run web test test-gl smoke gallery-smoke widgets-smoke clean
all: $(BUILD)/demo

$(BUILD):
	mkdir -p $@

$(BUILD)/demo: $(DEMO_SOURCES) | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $(GLFW_CFLAGS) demo.c $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

run: $(BUILD)/demo
	$(BUILD)/demo

web: $(WEB_FILES)

$(WEB_DIR):
	mkdir -p $@

$(WEB_DIR)/index.html: web/index.html | $(WEB_DIR)
	cp $< $@

$(WEB_DIR)/LICENSE.txt: LICENSE | $(WEB_DIR)
	cp $< $@

$(WEB_DIR)/font-license.md: docs/font-license.md | $(WEB_DIR)
	cp $< $@

$(WEB_DIR)/%.js $(WEB_DIR)/%.wasm: $(DEMO_SOURCES) Makefile | $(WEB_DIR)
	$(EMCC) $(CPPFLAGS) $(C99) $(CFLAGS) demo.c $(LDFLAGS) $(WEB_FLAGS) -lm $(LDLIBS) -o $(WEB_DIR)/$*.js

TEST_SOURCES = tests/layout.c tests/core.c tests/windows.c tests/widgets.c tests/navigation.c tests/value_controls.c tests/dialog_controls.c tests/views.c tests/editors.c tests/meters.c tests/file_dialog.c tests/properties.c tests/commands.c tests/logs.c tests/series.c tests/plot_engine.c tests/plot_charts.c tests/plot_fields.c tests/plot_spatial.c tests/plot_analysis.c tests/plot_layout.c tests/sheet_model.c tests/sheet_edit.c tests/sheet_view.c tests/extended_controls.c tests/hierarchy.c tests/code_editor.c tests/arrangement.c

$(BUILD)/test-core: $(TEST_SOURCES) w95.h tests/layout_fixture.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $(TEST_SOURCES) $(LDFLAGS) -lm $(LDLIBS) -o $@

test: $(BUILD)/test-core
	$(BUILD)/test-core

$(BUILD)/test-gl: tests/gl.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -I. $(shell pkg-config --cflags egl gl) tests/gl.c $(LDFLAGS) $(shell pkg-config --libs egl gl) -lm $(LDLIBS) -o $@

test-gl: $(BUILD)/test-gl
	$(BUILD)/test-gl

smoke: $(BUILD)/demo
	$(BUILD)/demo --smoke

gallery-smoke: $(BUILD)/demo
	$(BUILD)/demo --gallery-smoke

widgets-smoke: $(BUILD)/demo
	$(BUILD)/demo --widgets-smoke

clean:
	$(RM) $(BUILD)/demo $(BUILD)/test-core $(BUILD)/test-gl
	$(RM) $(WEB_FILES)
