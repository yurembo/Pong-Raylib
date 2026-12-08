# Makefile для raylib_app

RAYLIB_DIR = raylib-dist
RAYLIB_INC = -I$(RAYLIB_DIR)/include -I.
RAYLIB_LIB = -L$(RAYLIB_DIR)/lib

CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -std=c99
LDFLAGS ?= -lgdi32 -lglu32 -lopengl32 -lwinmm

TARGET  ?= raylib_app

SRC = main.c
OBJS = $(SRC:.c=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(RAYLIB_LIB) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ $(RAYLIB_INC)

run: $(TARGET)
	copy $(RAYLIB_DIR)\lib\raylib.dll .
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET) raylib.dll
