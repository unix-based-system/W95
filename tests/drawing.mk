.PHONY: test-drawing bench-drawing

$(BUILD)/test-drawing: tests/drawing.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-drawing: $(BUILD)/test-drawing
	$<

bench-drawing: $(BUILD)/test-drawing
	$< --bench

SDL3_CFLAGS ?= $(shell pkg-config --cflags sdl3)
SDL3_LIBS ?= $(shell pkg-config --libs sdl3)
MINIFB_LIBS ?= -lminifb

.PHONY: test-sdl3 test-minifb

$(BUILD)/test-sdl3: tests/desktop.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG -DW95_SDL3 $(SDL3_CFLAGS) $< $(LDFLAGS) $(SDL3_LIBS) -lm $(LDLIBS) -o $@

$(BUILD)/test-minifb: tests/desktop.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG -DW95_MINIFB $(MINIFB_CFLAGS) $< $(LDFLAGS) $(MINIFB_LIBS) -lm $(LDLIBS) -o $@

test-sdl3: $(BUILD)/test-sdl3
	SDL_VIDEO_DRIVER=dummy $<

test-minifb: $(BUILD)/test-minifb
	$<

$(BUILD)/test-vector: tests/vector.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

.PHONY: test-vector
test-vector: $(BUILD)/test-vector
	$<

test-drawing: test-vector

$(BUILD)/test-report: tests/report.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

.PHONY: test-report
test-report: $(BUILD)/test-report
	@work=$$(mktemp -d) || exit 1; \
	trap 'rm -f "$$work/test.pdf" "$$work/test.svg"; rmdir "$$work"' EXIT; \
	$< "$$work/test.pdf" "$$work/test.svg"

test-drawing: test-report
