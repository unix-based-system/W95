CC = gcc
CFLAGS ?= -O2
WARN = -Wall -Wextra -Wpedantic
C99 = -std=c99 $(WARN)
BUILD ?= build
GLFW_CFLAGS = $(shell pkg-config --cflags glfw3 gl)
GLFW_LIBS = $(shell pkg-config --libs glfw3 gl)

.PHONY: all run test test-gl smoke gallery-smoke widgets-smoke clean
all: $(BUILD)/demo

$(BUILD):
	mkdir -p $@

$(BUILD)/demo: demo.c demo_gallery.h demo_plot_fields.h demo_plot_spatial.h demo_plot_analysis.h demo_plot_charts.h demo_widgets.h demo_widget_controls.h demo_widget_data.h demo_widget_tree.h demo_widget_views.h demo_widget_editors.h demo_widget_meters.h demo_widget_files.h demo_widget_properties.h demo_widget_commands.h demo_widget_logs.h demo_widget_sheet.h demo_widget_hierarchy.h demo_widget_code.h demo_widget_arrangement.h demo_widget_extended.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $(GLFW_CFLAGS) demo.c $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

run: $(BUILD)/demo
	$(BUILD)/demo

TEST_SOURCES = tests/core.c tests/windows.c tests/widgets.c tests/navigation.c tests/value_controls.c tests/dialog_controls.c tests/views.c tests/editors.c tests/meters.c tests/file_dialog.c tests/properties.c tests/commands.c tests/logs.c tests/series.c tests/plot_engine.c tests/plot_charts.c tests/plot_fields.c tests/plot_spatial.c tests/plot_analysis.c tests/plot_layout.c tests/sheet_model.c tests/sheet_edit.c tests/sheet_view.c tests/extended_controls.c tests/hierarchy.c tests/code_editor.c tests/arrangement.c

$(BUILD)/test-core: $(TEST_SOURCES) w95.h | $(BUILD)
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
