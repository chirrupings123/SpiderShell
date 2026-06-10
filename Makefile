CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2
CPPFLAGS ?= -Iinclude

TARGET := bin/spidershell
SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))
TEST_TARGET := bin/parser_tests

.PHONY: all clean run test install uninstall

all: $(TARGET)

$(TARGET): $(OBJECTS) | bin
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

build bin:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

$(TEST_TARGET): tests/parser_tests.cpp src/parser.cpp | bin
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

test: $(TARGET) $(TEST_TARGET)
	./$(TEST_TARGET)
	./tests/integration.sh ./$(TARGET)

install: $(TARGET)
	install -d $(HOME)/.local/bin
	install -m 755 $(TARGET) $(HOME)/.local/bin/spidershell

uninstall:
	rm -f $(HOME)/.local/bin/spidershell

clean:
	rm -rf build bin
