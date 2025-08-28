# Simple AVRNTRU Makefile
# Simplified build system for the basic AVRNTRU implementation

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
INCLUDES = -Iinclude

# Source files for simplified implementation
SRCS = src/simple_avrntru.c src/simple_polynomial.c src/simple_keygen.c \
       src/simple_encrypt.c src/simple_decrypt.c src/simple_random.c

OBJS = $(SRCS:.c=.o)

# Examples
EXAMPLE_SRCS = examples/simple_test_example.c
EXAMPLE_BINS = examples/simple_test_example

# Default target
all: test_example

# Build the test example
test_example: $(EXAMPLE_BINS)

# Build example binary
examples/simple_test_example: examples/simple_test_example.o $(OBJS)
	$(CC) -o $@ $^ -lm

# Compile source files
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c -o $@ $<

# Run the simple test
test: examples/simple_test_example
	@echo "Running Simple AVRNTRU test..."
	./examples/simple_test_example

# Clean build files
clean:
	rm -f $(OBJS) examples/*.o $(EXAMPLE_BINS)

# Install (copy headers and library)
install: all
	@echo "Installing Simple AVRNTRU..."
	mkdir -p /usr/local/include/simple_avrntru
	mkdir -p /usr/local/lib
	cp include/simple_avrntru.h /usr/local/include/simple_avrntru/
	ar rcs libsimple_avrntru.a $(OBJS)
	cp libsimple_avrntru.a /usr/local/lib/

# Uninstall
uninstall:
	rm -rf /usr/local/include/simple_avrntru
	rm -f /usr/local/lib/libsimple_avrntru.a

# Create static library
lib: libsimple_avrntru.a

libsimple_avrntru.a: $(OBJS)
	ar rcs $@ $^

# Debug version with additional flags
debug: CFLAGS += -DDEBUG -g3
debug: all

# Create documentation (if doxygen is available)
docs:
	@if command -v doxygen >/dev/null 2>&1; then \
		echo "Generating documentation..."; \
		doxygen Doxyfile 2>/dev/null || echo "Warning: Doxyfile not found, skipping documentation"; \
	else \
		echo "Doxygen not found, skipping documentation"; \
	fi

# Show help
help:
	@echo "Simple AVRNTRU Makefile"
	@echo "======================="
	@echo "Available targets:"
	@echo "  all        - Build the test example (default)"
	@echo "  test_example - Build the test example"
	@echo "  test       - Run the test"
	@echo "  lib        - Create static library"
	@echo "  clean      - Clean build files"
	@echo "  debug      - Build with debug flags"
	@echo "  install    - Install library and headers"
	@echo "  uninstall  - Remove installed files"
	@echo "  docs       - Generate documentation (if doxygen available)"
	@echo "  help       - Show this help"

# Force rebuild
rebuild: clean all

# Show compiler and file information
info:
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Includes: $(INCLUDES)"
	@echo "Source files: $(SRCS)"
	@echo "Object files: $(OBJS)"
	@echo "Example files: $(EXAMPLE_SRCS)"
	@echo "Example binaries: $(EXAMPLE_BINS)"

.PHONY: all test_example test clean install uninstall lib debug docs help rebuild info