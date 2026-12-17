# Makefile 
CC = gcc
CFLAGS = -Wall -Wextra -ansi -pedantic -g
TARGET = assembler

# Source files
SOURCES = main.c assembler.c globals.c utils.c preprocessor.c symbol_table.c \
          first_pass.c second_pass.c instructions.c directives.c encoding.c output.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Build target
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET) *.ob *.ent *.ext *.am

# Rebuild
rebuild: clean all

.PHONY: all clean test rebuild