.PHONY: test-analysis bench-history

$(BUILD)/test-analysis: tests/analysis.c w95.h | $(BUILD)
	$(CC) $(CPPFLAGS) $(C99) $(CFLAGS) -UNDEBUG $< $(LDFLAGS) -lm $(LDLIBS) -o $@

test-analysis: $(BUILD)/test-analysis
	$<

bench-history: $(BUILD)/test-analysis
	$< --bench
