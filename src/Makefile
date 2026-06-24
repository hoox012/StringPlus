CC = gcc
AR = ar
ARFLAGS = rcs
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = --coverage

# Все исходники в одной строке
SRC = s21_string.c s21_bonus.c s21_helpers.c s21_sprintf.c s21_format_parser.c
OBJ = $(SRC:.c=.o)
GCOV_OBJ = $(SRC:.c=.gcov.o)

TARGET = s21_string.a
TEST_SRC = tests/test_sprintf.c
TEST_BIN = s21_tests

CHECK_FLAGS = $(shell pkg-config --libs check 2>/dev/null || echo -lcheck -lsubunit -lm -lpthread)

.PHONY: all clean test gcov_report rebuild style leaks

all: $(TARGET)

$(TARGET): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

%.gcov.o: %.c s21_string.h
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

test: $(TARGET)
	@if [ -n "$(TEST_SRC)" ]; then \
		$(CC) $(CFLAGS) $(TEST_SRC) $(TARGET) $(CHECK_FLAGS) -o $(TEST_BIN); \
		./$(TEST_BIN); \
	else \
		echo "No tests/*.c files found. Library build is OK."; \
	fi

gcov_report: clean $(GCOV_OBJ)
	$(AR) $(ARFLAGS) $(TARGET) $(GCOV_OBJ)
	@if [ -n "$(TEST_SRC)" ]; then \
		$(CC) $(CFLAGS) $(GCOV_FLAGS) $(TEST_SRC) $(TARGET) $(CHECK_FLAGS) -o $(TEST_BIN); \
		./$(TEST_BIN); \
		lcov -t "s21_string" -o s21_string.info -c -d .; \
		lcov -r s21_string.info "*/tests/*" -o s21_string.info; \
		genhtml -o report s21_string.info; \
		echo "Open report/index.html"; \
	else \
		echo "No tests/*.c files found. Add tests to generate gcov html report."; \
	fi

style:
	clang-format -n *.c *.h tests/*.c

leaks: test
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST_BIN)

clean:
	rm -rf *.o *.a *.gcda *.gcno *.gcov *.info $(TEST_BIN) report

rebuild: clean all
