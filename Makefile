
CC = gcc
WARN = -Wall -Wextra -std=c11
CFLAGS = $(WARN) -O2
DEPFLAGS = -MMD -MP

ALG_SRCS = src/basicos/bubble.c src/basicos/selection.c src/basicos/insertion.c \
           src/avancados/merge.c src/avancados/quick.c src/avancados/heap.c

SRCS = src/main.c $(ALG_SRCS)
TEST_SRCS = tests/test_basic.c $(ALG_SRCS)

OBJS = $(SRCS:.c=.o)
TEST_OBJS = $(TEST_SRCS:.c=.o)
ALL_OBJS = $(sort $(OBJS) $(TEST_OBJS))

TARGET = sort_main
TEST_TARGET = test_basic
PROF_TARGET = sort_profile

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(TEST_TARGET): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

bench: src/bench.c $(ALG_SRCS)
	$(CC) $(WARN) -O2 -o bench_sort src/bench.c $(ALG_SRCS)
	./bench_sort > docs/resultados.csv

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

test: $(TEST_TARGET)
	./$(TEST_TARGET)

coverage:
	$(MAKE) clean
	mkdir -p docs/gcov
	$(MAKE) CFLAGS="$(WARN) -O0 -g --coverage" test
	gcov -b $(ALG_SRCS:.c=.gcda) > docs/gcov/resumo.txt
	mv *.gcov docs/gcov/
	$(MAKE) clean
	cat docs/gcov/resumo.txt

profile: $(SRCS)
	$(CC) $(WARN) -O0 -g -pg -o $(PROF_TARGET) $(SRCS)
	./$(PROF_TARGET) 10000
	gprof $(PROF_TARGET) gmon.out > docs/perfil_bruto.txt

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(PROF_TARGET) bench_sort $(ALL_OBJS) $(ALL_OBJS:.o=.d) \
	      $(ALL_OBJS:.o=.gcda) $(ALL_OBJS:.o=.gcno) *.gcov gmon.out

.PHONY: all test coverage profile cppcheck bench clean

-include $(ALL_OBJS:.o=.d)

# Análise estática
cppcheck:
	cppcheck --enable=warning,style,performance,portability --std=c11 \
	  --inline-suppr --suppress=missingIncludeSystem src tests 2> docs/cppcheck_bruto.txt
	@echo "Resultado em docs/cppcheck_bruto.txt"
