CC = g++

#que pour mon mac
SFML2 = /opt/homebrew/opt/sfml@2

CFLAGS = -std=c++11 -g -I$(SFML2)/include -Iinclude
LIBS   = -L$(SFML2)/lib -lsfml-graphics -lsfml-window -lsfml-system -Wl,-rpath,$(SFML2)/lib

SRC = src
BIN = bin
OUT = app

SOURCES = $(wildcard $(SRC)/*.cpp) \
          $(wildcard $(SRC)/UI/*.cpp) \
          $(wildcard $(SRC)/UI/View/*.cpp) \
					$(wildcard $(SRC)/Model/systems/*.cpp) \
          $(wildcard $(SRC)/UI/Input/*.cpp) \
          $(wildcard $(SRC)/UI/Assets/*.cpp) \
          $(wildcard $(SRC)/Model/*.cpp) \
          $(wildcard $(SRC)/Model/rules/*.cpp) \
          $(wildcard $(SRC)/Model/store/*.cpp) \
          $(wildcard $(SRC)/Model/manager/*.cpp) \
          $(wildcard $(SRC)/Controller/*.cpp) \
          $(wildcard $(SRC)/Config/*.cpp) \
          $(wildcard $(SRC)/View/*.cpp) \
          $(wildcard $(SRC)/Utils/*.cpp)

OBJECTS = $(patsubst $(SRC)/%.cpp,$(BIN)/%.o,$(SOURCES))
OBJECTS := $(filter-out $(BIN)/Model/Components.o,$(OBJECTS))

JSON = include/nlohmann/json.hpp

all: dep $(OUT)

dep :
	@if [ ! -f $(JSON) ]; then \
	  echo "Error: nlohmann/json.hpp not found at $(JSON)."; \
	  echo "Please install nlohmann-json and ensure 'include/nlohmann/json.hpp' exists."; \
	  echo "Options:"; \
	  echo "  - macOS (Homebrew): brew install nlohmann-json"; \
	  echo "  - Manual: download single header from https://github.com/nlohmann/json/releases and place it at include/nlohmann/json.hpp"; \
	  exit 1; \
  fi

$(OUT): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(BIN)/%.o: $(SRC)/%.cpp
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(OUT)

clean:
	rm -rf $(BIN) $(OUT)
	@rm -rf bin/tests

lint:
		echo "- clang-tidy not found, falling back to cppcheck"; \
		command -v cppcheck >/dev/null 2>&1 || { echo "Error: cppcheck not found. Install with 'brew install cppcheck'."; exit 127; }; \
		cppcheck --enable=warning,style,performance,portability \
		  --std=c++11 --language=c++ --platform=unix64 --inline-suppr \
		  --suppress=missingIncludeSystem \
		  -Iinclude src include; \


cleanRun:
	rm -rf $(BIN) $(OUT) && $(CC) $(CFLAGS) -o $@ $^ $(LIBS) && ./$(OUT)

.PHONY: all run clean test test-verbose clean-test

# Test configuration
TEST_DIR = tests
TEST_BIN = bin/tests
TEST_EXEC = test_runner

# Build minimal object files needed for tests (no main.o, no UI)
TEST_OBJECTS = bin/Model/store/Board.o \
               bin/Model/store/Entity.o \
               bin/Model/store/EntityRegistry.o \
               bin/Model/GameState.o \
               bin/Model/manager/EntityManager.o \
               bin/Model/rules/RuleEngine.o \
               bin/Model/rules/Behaviors.o \
               bin/Model/systems/PushSystem.o \
               bin/Model/systems/InteractionResolver.o \
               bin/Model/systems/RuleDetector.o \
               bin/Utils/Helper.o \
               bin/Utils/Logger.o

# Create test binary
$(TEST_BIN)/$(TEST_EXEC): $(TEST_DIR)/test_*.cpp $(TEST_OBJECTS)
	@mkdir -p $(TEST_BIN)
	@echo "Building test suite with $(words $(wildcard $(TEST_DIR)/test_*.cpp)) test files..."
	$(CC) $(CFLAGS) -Iexternal/catch2 -o $@ $(TEST_DIR)/test_*.cpp $(TEST_OBJECTS)

# Run all tests
test: $(TEST_BIN)/$(TEST_EXEC)
	@echo "=== Running Test Suite ==="
	@./$(TEST_BIN)/$(TEST_EXEC)

# Clean test binaries
clean-test:
	@rm -rf $(TEST_BIN)
