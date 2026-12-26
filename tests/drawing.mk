.PHONY: test-drawing bench-drawing

$(BUILD)/test-drawing: tests/drawing.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-drawing: $(BUILD)/test-drawing
	$<

bench-drawing: $(BUILD)/test-drawing
	$< --bench
