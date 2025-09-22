# Compiler and base flags
CC       ?= gcc
CFLAGS   ?= -g -Wall
CPPFLAGS += $(shell pkg-config --cflags criterion 2>/dev/null)
LDLIBS   += $(shell pkg-config --libs   criterion 2>/dev/null)

# Fallback if pkg-config isn't present or criterion.pc not found
ifeq ($(strip $(LDLIBS)),)
  LDLIBS += -lcriterion -lpthread
endif

# Sources / objects
SRCS   := $(wildcard src/*.c)
HEADERS:= $(wildcard src/*.h)
OBJS   := $(patsubst src/%.c,bin/%.o,$(SRCS))

TARGET := unit_tests

.PHONY: all clean test

all: $(TARGET)

# Link test runner with objects; put libs at the end
$(TARGET): bin $(OBJS) unit_tests.c
	$(CC) $(CFLAGS) $(CPPFLAGS) $(OBJS) unit_tests.c -o $@ $(LDLIBS)

# Compile sources into bin/*.o
bin/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Run tests (separate from build)
test: $(TARGET)
	./$(TARGET) -j1 --timeout 10

bin:
	mkdir -p bin

clean:
	rm -rf bin $(TARGET) debug

.PHONY: all
all: $(TARGET) test