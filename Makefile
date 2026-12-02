CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

LAB_BINS = Lab_11_1/Lab_11_1 Lab_11_2/Lab_11_2 Lab_11_3/Lab_11_3 Lab_11_4/Lab_11_4
TEST_BINS = tests/UnitTest_11_1 tests/UnitTest_11_2 tests/UnitTest_11_3 tests/UnitTest_11_4

.PHONY: all labs tests test clean

all: labs tests

labs: $(LAB_BINS)

tests: $(TEST_BINS)

Lab_11_1/Lab_11_1: Lab_11_1/Lab_11_1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

Lab_11_2/Lab_11_2: Lab_11_2/Lab_11_2.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

Lab_11_3/Lab_11_3: Lab_11_3/Lab_11_3.cpp Lab_11_3/input_utils.cpp Lab_11_3/hotel_file.cpp Lab_11_3/input_utils.h Lab_11_3/hotel_file.h
	$(CXX) $(CXXFLAGS) Lab_11_3/Lab_11_3.cpp Lab_11_3/input_utils.cpp Lab_11_3/hotel_file.cpp -o $@

Lab_11_4/Lab_11_4: Lab_11_4/Lab_11_4.cpp Lab_11_4/input_utils.cpp Lab_11_4/file_words.cpp Lab_11_4/input_utils.h Lab_11_4/file_words.h
	$(CXX) $(CXXFLAGS) Lab_11_4/Lab_11_4.cpp Lab_11_4/input_utils.cpp Lab_11_4/file_words.cpp -o $@

tests/UnitTest_11_1: tests/UnitTest_11_1.cpp Lab_11_1/Lab_11_1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

tests/UnitTest_11_2: tests/UnitTest_11_2.cpp Lab_11_2/Lab_11_2.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

tests/UnitTest_11_3: tests/UnitTest_11_3.cpp Lab_11_3/input_utils.cpp Lab_11_3/hotel_file.cpp Lab_11_3/input_utils.h Lab_11_3/hotel_file.h
	$(CXX) $(CXXFLAGS) tests/UnitTest_11_3.cpp Lab_11_3/input_utils.cpp Lab_11_3/hotel_file.cpp -o $@

tests/UnitTest_11_4: tests/UnitTest_11_4.cpp Lab_11_4/input_utils.cpp Lab_11_4/file_words.cpp Lab_11_4/input_utils.h Lab_11_4/file_words.h
	$(CXX) $(CXXFLAGS) tests/UnitTest_11_4.cpp Lab_11_4/input_utils.cpp Lab_11_4/file_words.cpp -o $@

test: tests
	@for t in $(TEST_BINS); do \
		echo "===> Running $$t <==="; \
		$$t || exit 1; \
	done

clean:
	rm -f $(LAB_BINS) $(TEST_BINS) *.o */*.o *.tmp */*.tmp *.dat *.bin
