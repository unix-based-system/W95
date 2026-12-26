.PHONY: test-studio

$(BUILD)/test-studio: tests/studio.c tests/layout_fixture.h demos/demo_studio.h w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-studio: $(BUILD)/test-studio
	$<
