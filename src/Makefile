CXX = g++
CXXFLAGS = -Wall -Werror -Wextra -std=c++20 -pedantic
LFLAGS = -lgtest -lgtest_main -lpthread
GCOVFLAGS = -fprofile-arcs -ftest-coverage

REPORT_DIR = report

.PHONY: all clean test gcov_report s21_matrix_oop.a

all: s21_matrix_oop.a

s21_matrix_oop.a: s21_matrix_oop.o
	ar rcs $@ $^

s21_matrix_oop.o: s21_matrix_oop.cpp s21_matrix_oop.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

s21_matrix_test.o: s21_matrix_test.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: s21_matrix_oop.a s21_matrix_test.o
	$(CXX) $(CXXFLAGS) s21_matrix_test.o s21_matrix_oop.a -o test_runner $(LFLAGS)
	./test_runner

gcov_report: CXXFLAGS += $(GCOVFLAGS)
gcov_report: clean
	$(CXX) $(CXXFLAGS) s21_matrix_oop.cpp s21_matrix_test.cpp -o gcov_runner $(LFLAGS)
	./gcov_runner
	mkdir -p $(REPORT_DIR)
	lcov -c -d . -o $(REPORT_DIR)/gcov_report.info --ignore-errors mismatch 2>/dev/null
	lcov --extract $(REPORT_DIR)/gcov_report.info '*s21_matrix_oop.cpp' -o $(REPORT_DIR)/gcov_report.info
	genhtml -o $(REPORT_DIR) $(REPORT_DIR)/gcov_report.info

clean:
	rm -rf *.a *.o *.gcno *.gcda test_runner gcov_runner $(REPORT_DIR)