CC := gcc
CFLAGS := -Wall -Iinclude

SRCDIR := src
BUILDDIR := build
TARGET := $(BUILDDIR)/life

SRCS := main.c $(wildcard $(SRCDIR)/*.c)
OBJS := $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
