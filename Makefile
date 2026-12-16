CC = cc
CFLAGS ?= -Wall -Wextra
SOURCES := $(wildcard task*/*.c)
TARGETS := $(patsubst %.c,bin/%,$(SOURCES))

.PHONY: all clean
all: $(TARGETS)

bin/%: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf bin
