# =========================================================
# Makefile — Estruturas de Dados em C
# Targets: all | run | clean
# =========================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -O2 -std=c11
TARGET  = data_structures

SRCS    = main.c          \
          list/list.c     \
          stack/stack.c   \
          queue/queue.c   \
          tree/tree.c     \
          graph/graph.c

OBJS    = $(SRCS:.c=.o)

# ---- targets ----

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Compilado com sucesso: ./$(TARGET)"

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
	@echo "Arquivos removidos."
