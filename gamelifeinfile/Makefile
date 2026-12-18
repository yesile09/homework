CC := gcc
CFLAGS := -Wall -Wextra -std=c99 -O2 -Iinclude

SRCDIR := src
BUILDDIR := build
TARGET := $(BUILDDIR)/life

SRCS := main.c $(wildcard $(SRCDIR)/*.c)
OBJS := $(patsubst %.c,$(BUILDDIR)/%.o,$(notdir $(SRCS)))

vpath %.c . $(SRCDIR)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(BUILDDIR)/%.o: %.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILDDIR)

.PHONY: all clean

