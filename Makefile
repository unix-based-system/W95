CC = gcc
CFLAGS ?= -O2
WARN = -Wall -Wextra -Wpedantic
C99 = -std=c99 $(WARN)
BUILD ?= build
GLFW_CFLAGS = $(shell pkg-config --cflags glfw3 gl)
GLFW_LIBS = $(shell pkg-config --libs glfw3 gl)

.PHONY: all run test test-gl smoke clean
all: $(BUILD)/demo

$(BUILD):
	mkdir -p $@

$(BUILD)/demo: demo.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) $(GLFW_CFLAGS) demo.c $(LDFLAGS) $(GLFW_LIBS) -lm $(LDLIBS) -o $@

run: $(BUILD)/demo
	$(BUILD)/demo

$(BUILD)/test-core: tests/core.c tests/windows.c tests/widgets.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG tests/core.c tests/windows.c tests/widgets.c $(LDFLAGS) -lm $(LDLIBS) -o $@

test: $(BUILD)/test-core
	$(BUILD)/test-core

$(BUILD)/test-gl: tests/gl.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -I. $(shell pkg-config --cflags egl gl) tests/gl.c $(LDFLAGS) $(shell pkg-config --libs egl gl) -lm $(LDLIBS) -o $@

test-gl: $(BUILD)/test-gl
	$(BUILD)/test-gl

smoke: $(BUILD)/demo
	$(BUILD)/demo --smoke

clean:
	$(RM) $(BUILD)/demo $(BUILD)/test-core $(BUILD)/test-gl
