CC = gcc
EMCC ?= emcc
CFLAGS ?= -O2
WARN = -Wall -Wextra -Wpedantic
C99 = -std=c99 $(WARN)
BUILD ?= build
GLFW_CFLAGS = $(shell pkg-config --cflags glfw3 gl)
GLFW_LIBS = $(shell pkg-config --libs glfw3 gl)
DEMO_SOURCES = demos/demo.c $(wildcard demos/demo_*.h demos/plots/*.h demos/widgets/*.h) w95.h
WEB_DIR = $(BUILD)/web
WEB_FILES = $(addprefix $(WEB_DIR)/,index.html index.js index.wasm LICENSE.txt font-license.md)
WEB_FLAGS = -sUSE_GLFW=3 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH=1 -sSTACK_SIZE=1MB -sENVIRONMENT=web

.PHONY: all release run web test test-images test-image-config test-image-interop test-resample demo-nodes test-nodes nodes-smoke bench-resample bench-resample-large demo-resample test-gl smoke gallery-smoke widgets-smoke clean distclean
all: $(BUILD)/demo

$(BUILD):
	mkdir -p $@

release: demo

demo: private override CFLAGS += -DNDEBUG
$(BUILD)/demo: | $(BUILD)
demo $(BUILD)/demo: $(DEMO_SOURCES) Makefile
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $(GLFW_CFLAGS) demos/demo.c $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

run: $(BUILD)/demo
	$(BUILD)/demo

$(BUILD)/demo-nodes: demos/demo_nodes.c demos/demo_nodes.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $(GLFW_CFLAGS) $< $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

demo-nodes: $(BUILD)/demo-nodes
	$<

nodes-smoke: $(BUILD)/demo-nodes
	$< --smoke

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
	$(EMCC) $(CPPFLAGS) $(C99) $(CFLAGS) demos/demo.c $(LDFLAGS) $(WEB_FLAGS) -lm $(LDLIBS) -o $(WEB_DIR)/$*.js

TEST_SOURCES = tests/layout.c tests/core.c tests/focus.c tests/windows.c tests/widgets.c tests/navigation.c tests/value_controls.c tests/dialog_controls.c tests/views.c tests/editors.c tests/meters.c tests/file_dialog.c tests/properties.c tests/commands.c tests/logs.c tests/series.c tests/plot_engine.c tests/plot_charts.c tests/plot_fields.c tests/plot_spatial.c tests/plot_analysis.c tests/plot_layout.c tests/sheet_model.c tests/sheet_edit.c tests/sheet_view.c tests/extended_controls.c tests/hierarchy.c tests/code_editor.c tests/arrangement.c

$(BUILD)/test-core: $(TEST_SOURCES) w95.h tests/layout_fixture.h demos/demo_symbols.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $(TEST_SOURCES) $(LDFLAGS) -lm $(LDLIBS) -o $@

test: $(BUILD)/test-core test-presentations test-fonts test-images test-resample test-nodes test-science test-engineering test-styles
	$(BUILD)/test-core

.PHONY: test-fonts
FONT_TESTS = $(addprefix $(BUILD)/test-,fonts icons tt_fuzz)

$(FONT_TESTS): $(BUILD)/test-%: tests/%.c tests/layout_fixture.h demos/demo_symbols.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-fonts: $(FONT_TESTS)
	@file=$$(mktemp) || exit 1; \
	trap 'rm -f "$$file"' EXIT; \
	$(BUILD)/test-fonts "$$file"
	$(BUILD)/test-icons
	$(BUILD)/test-tt_fuzz

$(BUILD)/test-nodes: tests/nodes.c tests/layout_fixture.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-nodes: $(BUILD)/test-nodes
	@file=$$(mktemp) || exit 1; \
	trap 'rm -f "$$file"' EXIT; \
	$(BUILD)/test-nodes "$$file"

$(BUILD)/test-resample: tests/resample.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-resample: $(BUILD)/test-resample
	$<

bench-resample: $(BUILD)/test-resample
	$< --bench

bench-resample-large: $(BUILD)/test-resample
	$< --bench-callback

$(BUILD)/demo-resample: demos/demo_resample.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $< $(LDFLAGS) -lm $(LDLIBS) -o $@

demo-resample: $(BUILD)/demo-resample
	$< $(BUILD)/resample.png

$(BUILD)/test-images: tests/images.c tests/png.c tests/jpeg_decode.c tests/jpeg_encode.c tests/image_picker.c demos/demo_image_picker.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $(filter %.c,$^) $(LDFLAGS) -lm $(LDLIBS) -o $@

test-images: $(BUILD)/test-images
	@work=$$(mktemp -d) || exit 1; \
	trap 'rm -f "$$work/image-test.bin"; rmdir "$$work"' EXIT; \
	$(BUILD)/test-images "$$work/image-test.bin"

test-image-config:
	CC="$(CC)" CXX="$(CXX)" python3 tests/image_config.py

$(BUILD)/image-tool: tests/image_tool.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-image-interop: $(BUILD)/image-tool
	python3 tests/image_interop.py $< $(IMAGE_FILES)

$(BUILD)/test-gl: tests/gl.c w95.h demos/demo_symbols.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -I. $(shell pkg-config --cflags egl gl) tests/gl.c $(LDFLAGS) $(shell pkg-config --libs egl gl) -lm $(LDLIBS) -o $@

test-gl: $(BUILD)/test-gl
	$(BUILD)/test-gl

.PHONY: test-glfw-focus
$(BUILD)/test-glfw-focus: tests/glfw_focus.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $(shell pkg-config --cflags glfw3) $< $(LDFLAGS) $(shell pkg-config --libs glfw3) -lm $(LDLIBS) -o $@

test-glfw-focus: $(BUILD)/test-glfw-focus
	$<

.PHONY: test-presentations test-glfw-presentations bench-presentations surfaces-smoke

$(BUILD)/test-presentations: tests/presentations.c tests/layout_fixture.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-presentations: $(BUILD)/test-presentations
	$<

$(BUILD)/test-glfw-presentations: tests/glfw_presentations.c demos/demo_symbols.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $(GLFW_CFLAGS) $< $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

test-glfw-presentations: $(BUILD)/test-glfw-presentations
	$<

bench-presentations: $(BUILD)/test-glfw-presentations
	$< --bench

surfaces-smoke: $(BUILD)/demo
	$< --surfaces-smoke

smoke: $(BUILD)/demo
	$(BUILD)/demo --smoke
	$(BUILD)/demo --smoke --nodes

gallery-smoke: $(BUILD)/demo
	$(BUILD)/demo --gallery-smoke
	$(BUILD)/demo --smoke --scene --dark --scale 2
	$(BUILD)/demo --smoke --axes
	$(BUILD)/demo --smoke --stress

widgets-smoke: $(BUILD)/demo
	$(BUILD)/demo --widgets-smoke

.PHONY: test-styles themes-smoke bench-styles

STYLE_TESTS = skin skin_controls skin_fonts skin_science theme_io style_editor
STYLE_BINS = $(addprefix $(BUILD)/test-,$(STYLE_TESTS))

$(STYLE_BINS): $(BUILD)/test-%: tests/%.c w95.h tests/layout_fixture.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

$(BUILD)/test-skin_fonts: demos/demo_symbols.h
$(BUILD)/test-style_editor: demos/demo_style.h

test-styles: $(STYLE_BINS)
	@set -e; for test in $^; do "$$test"; done

themes-smoke: $(BUILD)/demo
	$< --themes-smoke

bench-styles: $(BUILD)/test-skin
	$< --bench

.PHONY: engineering-smoke test-engineering bench-engineering

engineering-smoke: $(BUILD)/demo
	$< --engineering-smoke

ENGINEERING_TESTS = engineering model_viewer scientific_image gizmo geometry_import
ENGINEERING_BINS = $(addprefix $(BUILD)/test-,$(ENGINEERING_TESTS))

$(ENGINEERING_BINS): $(BUILD)/test-%: tests/%.c w95.h tests/layout_fixture.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-engineering: $(ENGINEERING_BINS)
	@set -e; for test in $^; do "$$test"; done

bench-engineering: $(ENGINEERING_BINS)
	$(BUILD)/test-engineering --bench
	$(BUILD)/test-model_viewer --bench
	$(BUILD)/test-scientific_image --bench

SCENE_TESTS = themes colors camera ticks axes3 fit_edges scene3 scene_edges scene_cache geometry_export
SCENE_BINS = $(addprefix $(BUILD)/test-,$(SCENE_TESTS))

.PHONY: test-science test-optional bench-plots bench-ui bench-zoom

$(SCENE_BINS): $(BUILD)/test-%: tests/%.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-science: $(SCENE_BINS)
	@set -e; for test in $^; do "$$test"; done

test-optional:
	CC="$(CC)" CXX="$(CXX)" python3 tests/optional.py

$(BUILD)/plot_bench $(BUILD)/ui_bench $(BUILD)/zoom_bench: $(BUILD)/%: tests/%.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

bench-plots: $(BUILD)/plot_bench $(BUILD)/test-scene_cache $(BUILD)/test-axes3
	$<
	$(BUILD)/test-scene_cache --bench
	$(BUILD)/test-axes3 --bench

bench-ui: $(BUILD)/ui_bench
	$<

bench-zoom: $(BUILD)/zoom_bench
	$<

clean:
	$(RM) demo
	$(RM) $(STYLE_BINS) $(FONT_TESTS) $(SCENE_BINS) $(ENGINEERING_BINS) $(BUILD)/plot_bench $(BUILD)/ui_bench $(BUILD)/zoom_bench
	$(RM) $(BUILD)/demo-nodes $(BUILD)/test-nodes
	$(RM) $(BUILD)/test-presentations $(BUILD)/test-glfw-presentations
	$(RM) $(BUILD)/demo $(BUILD)/test-core $(BUILD)/test-gl $(BUILD)/test-glfw-focus $(BUILD)/test-images $(BUILD)/image-tool $(BUILD)/test-resample $(BUILD)/demo-resample $(BUILD)/resample.png
	$(RM) $(WEB_FILES)

distclean:
ifeq ($(BUILD),build)
	$(RM) demo
	if test -d build; then rm -r -- build; fi
else
	$(error distclean only removes the default build directory)
endif

.PHONY: test-application
$(BUILD)/test-application: tests/application.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-application: $(BUILD)/test-application
	$<

include tests/studio.mk tests/drawing.mk tests/analysis.mk

test: test-application test-studio test-drawing test-analysis
clean: clean-application
.PHONY: clean-application
clean-application:
	$(RM) $(BUILD)/test-vector $(BUILD)/test-report $(BUILD)/test-sdl3 $(BUILD)/test-minifb
	$(RM) $(BUILD)/test-application $(BUILD)/test-studio $(BUILD)/test-drawing $(BUILD)/test-analysis

.PHONY: lab-smoke
lab-smoke: $(BUILD)/demo
	$< --lab-smoke
