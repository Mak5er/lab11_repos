CC = clang
CFLAGS = -std=c17 -Wall -Wextra
CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra

LAB_BINS = Lab_11_1_C/Lab_11_1_C Lab_11_1_CPP/Lab_11_1_CPP
TEST_BINS = tests/UnitTest_11_1_C tests/UnitTest_11_1_CPP

.PHONY: all labs tests test clean

all: labs tests

labs: $(LAB_BINS)

tests: $(TEST_BINS)

Lab_11_1_C/Lab_11_1_C: Lab_11_1_C/Lab_11_1_C.c
	$(CC) $(CFLAGS) $< -o $@

Lab_11_1_CPP/Lab_11_1_CPP: Lab_11_1_CPP/Lab_11_1_CPP.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

tests/UnitTest_11_1_C: tests/UnitTest_11_1_C.cpp Lab_11_1_C/Lab_11_1_C.c
	$(CC) $(CFLAGS) -Dmain=lab_11_1_c_main -c Lab_11_1_C/Lab_11_1_C.c -o Lab_11_1_C/Lab_11_1_C_test.o
	$(CXX) $(CXXFLAGS) tests/UnitTest_11_1_C.cpp Lab_11_1_C/Lab_11_1_C_test.o -o $@

tests/UnitTest_11_1_CPP: tests/UnitTest_11_1_CPP.cpp Lab_11_1_CPP/Lab_11_1_CPP.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: tests
	@for t in $(TEST_BINS); do \
		echo "===> Running $$t <==="; \
		$$t || exit 1; \
	done

clean:
	rm -f $(LAB_BINS) $(TEST_BINS) *.o */*.o *.tmp */*.tmp *.dat *.bin
