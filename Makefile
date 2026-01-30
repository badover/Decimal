CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
COVERAGE = --coverage

SRC_DIR := ./
OBJ_DIR := ./obj
TESTS_DIR = TESTS
GCOV_DIR = BUILD
REPORT_DIR = report_gcov

TEST_BINARY=$(TESTS_DIR)/text.out
REPORT_BINARE = $(REPORT_DIR)/report.out

REPORT_FILE = $(REPORT_DIR)/report.html
OPEN_REPORT = open $(REPORT_FILE)
HEADERS = my_decimal.h

SOURCES = $(wildcard *.c) $(wildcard utils/*.c)
OBJECSTS :=$(SOURCES:%.c=$(OBJ_DIR)/%.o)

GCOV_OBJECTS := $(SOURCES:%=$(GCOV_DIR)/%.o)

UNAME_S := $(shell uname -s)
UNAME_O := $(shell uname -o)
ifeq ($(UNAME_S), Linux)
	GCOV_FLAGS := --gcov-exclude $(TESTS_DIR)
	LEAKS_CMD := CK_FORK=no valgrind --tool=memcheck --leak-check=full --track-origins=yes -s $(TEST_BINARY)
	INSTALL_CMD := apt -y
endif

# ifeq ($(UNAME_S), Darwin)
# 	GCOV_FLAGS := 
# 	LEAKS_CMD := 
# 	INSTALL_CMD := brew
# endif

ifeq (($UNAME_O), Linux)
	CFLAGS += -DALPINE
	INSTALL_CMD := apt -y
endif

$(GCOV_DIR)/%.c.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(COVERAGE) -c $< -o $@

$(OBJ_DIR)/%.o:%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


my_decimal.a: $(OBJECSTS)
	ar rc my_decimal.a $(OBJECSTS)
	ranlib my_decimal.a

compile_gcov: $(GCOV_OBJECTS)
	ar rc my_decimal.a $(GCOV_OBJECTS)
	ranlib my_decimal.a
	rm -rf ./**/*.o

gcov_report: clean compile_gcov $(SOURCES)
	mkdir -p $(REPORT_DIR)
	$(CC) $(CFLAGS) $(COVERAGE) $(TESTS_DIR)/*.c $(HEADERS) my_decimal.a -o $(REPORT_BINARE) `pkg-config --cflags --libs check`
	$(REPORT_BINARE)
	gcovr $(GCOV_FLAGS) -o $(REPORT_FILE) --html-details --exclude-directories TESTS
	make clean_gcoverage
	$(OPEN_REPORT)

test: clean compile_gcov $(SOURCES)
	$(CC) $(CFLAGS) $(COVERAGE) $(TESTS_DIR)/*.c s21_decimal.a -o $(TEST_BINARY) `pkg-config --cflags --libs check`
	$(TEST_BINARY)
	gcovr $(GCOV_FLAGS) -s

leaks: clean my_decimal.a $(SOURCES)
	$(CC) $(CFLAGS) $(COVERAGE) $(TESTS_DIR)/*.c my_decimal.a -o $(TEST_BINARY) `pkg-config --cflags --libs check`
	$(LEAKS_CMD) || true

main: my_decimal.a main.o
	$(CC) $(CFLAGS) $(OBJ_DIR)/main.o my_decimal.a -o main -lm

all: main

run: main
	./main

clean_gcoverage:
	rm -rf $(GCOV_DIR) 2> /dev/null
	find . -name ".gcno" -type f -delete
	find . -name ".gcda" -type f -delete
	find . -name ".o" -type f -delete
	find . -name ".out" -type f -delete	

clean: clean_gcoverage
	rm -rf ./**/*.a ./**/*.info ./**/*.gcov 2> /dev/null
	rm -f my_decimal.a 2> /dev/null
	rm -rf $(REPORT_DIR) 2> /dev/null