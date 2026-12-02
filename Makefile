CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

LAB_BINS = Lab_11_1/Lab_11_1
TEST_BINS = tests/UnitTest_11_1

.PHONY: all labs tests test clean

all: labs tests

labs: $(LAB_BINS)

tests: $(TEST_BINS)

Lab_11_1/Lab_11_1: Lab_11_1/Lab_11_1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

tests/UnitTest_11_1: tests/UnitTest_11_1.cpp Lab_11_1/Lab_11_1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: tests
	@for t in $(TEST_BINS); do \
		echo "===> Running $$t <==="; \
		$$t || exit 1; \
	done

clean:
	rm -f $(LAB_BINS) $(TEST_BINS) *.o */*.o *.tmp */*.tmp *.dat *.bin
