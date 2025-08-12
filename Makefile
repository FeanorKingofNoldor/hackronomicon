# Hackronomicon Makefile

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lncurses

# Target executable
TARGET = hackronomicon

# Source and object files
SOURCES = hackronomicon.c ui.c mode.c menu.c target.c tools.c config.c targets.c
OBJECTS = $(SOURCES:.c=.o)

# Headers
HEADERS = hackronomicon.h ui.h mode.h menu.h target.h tools.h config.h target.h

# Default target
all: $(TARGET)

# Link objects into executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compile source files to objects
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJECTS) $(TARGET)

# Phony targets
.PHONY: all clean