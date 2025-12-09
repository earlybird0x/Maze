CC = g++ -Wall -Werror -Wextra
FILES = $(shell find . -name "*.cc")
HEADERS = $(shell find . -name "*.h")
TESTFILES = tests/*.cc
MODELFILES = $(shell find model/ -name "*.cc")
GTEST_FLAGS = -lgtest -lgtest_main
GCOV_FLAGS := -fprofile-arcs -ftest-coverage -O0 -g --coverage
APP = build/MazeApp
IGNORELCOV = --ignore-errors mismatch --ignore-errors inconsistent
REPORT_DIR = report/index.html
DVI_HTML_DIR := /dvi/html/index.html

ifeq ($(shell uname -r | grep WSL -o), WSL)
	HTML_OPEN = @echo -e '\n'HTML $@ is here --\> $(shell pwd)/$(REPORT_DIR)
else ifeq ($(shell uname -s), Linux)
	HTML_OPEN = @xdg-open .$(REPORT_DIR)
else
	HTML_OPEN = @open .$(REPORT_DIR)
endif

ifeq ($(shell uname -r | grep WSL -o), WSL)
	DVI_HTML_OPEN = @echo -e '\n'HTML $@ is here --\> $(shell pwd)/$(DVI_HTML_DIR)
else ifeq ($(shell uname -s), Linux)
	DVI_HTML_OPEN = @xdg-open .$(DVI_HTML_DIR)
else
	DVI_HTML_OPEN = @open .$(DVI_HTML_DIR)
endif

all: rebuild

rebuild: clean build run

build:
	mkdir build && cd build && cmake .. && cmake --build .

run:
	./$(APP)

test:
	$(CC) $(TESTFILES) $(MODELFILES) $(GTEST_FLAGS) -o test
	./test

gcov_report:
	@rm -rf report
	$(CC) $(TESTFILES) $(MODELFILES) -o gcov_report.out $(GTEST_FLAGS) $(GCOV_FLAGS)
	./gcov_report.out
	lcov -t "Maze" -o maze.info -c -d . -q --no-external $(IGNORELCOV)
	lcov --remove maze.info "tests/*.cc" -o maze.info
	genhtml -o report/html maze.info -q
	@rm -f *.info *.gcda *gcno gcov_report.out
	@rm -f *.o
	$(HTML_OPEN)

dvi:
# 	ifeq ("", "$(shell which doxygen)")
# 		$(error "Please install doxygen")
# 	endif
	$(MAKE) --directory=doxygen
	$(DVI_HTML_OPEN)

style:
	@clang-format -i --style=Google --verbose $(FILES) $(HEADERS)

clean:
	rm -rf build test report dvi CMakeLists.txt.user*
