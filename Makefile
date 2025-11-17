CC = g++

# change this if SFML is elsewhere
SFML2 = /opt/homebrew/opt/sfml@2

CFLAGS = -std=c++11 -I$(SFML2)/include -Iinclude
LIBS   = -L$(SFML2)/lib -lsfml-graphics -lsfml-window -lsfml-system -Wl,-rpath,$(SFML2)/lib

SRC = src
BIN = bin
OUT = app

# grab all cpp files automatically (so we can add files without touching the Makefile)
SOURCES = $(wildcard $(SRC)/*.cpp) \
          $(wildcard $(SRC)/UI/*.cpp) \
          $(wildcard $(SRC)/Model/*.cpp) \
		  $(wildcard $(SRC)/Controller/*.cpp) \
		  $(wildcard $(SRC)/Config/*.cpp) \
		  $(wildcard $(SRC)/View/*.cpp) \
		  $(wildcard $(SRC)/Utils/*.cpp)
OBJECTS = $(patsubst $(SRC)/%.cpp,$(BIN)/%.o,$(SOURCES))

JSON = include/nlohmann/json.hpp

all: dep $(OUT)

dep :
	@if [ ! -f $(JSON) ]; then \
        echo "nlohmann-json not found. Installing..."; \
        mkdir -p include/nlohmann; \
        curl -o include/nlohmann/json.hpp https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp; \
        echo "nlohmann-json installed successfully!"; \
  fi

$(OUT): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(BIN)/%.o: $(SRC)/%.cpp
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(OUT)
	./$(OUT)

clean:
	rm -rf $(BIN) $(OUT) $(JSON)

lint:
		echo "- clang-tidy not found, falling back to cppcheck"; \
		command -v cppcheck >/dev/null 2>&1 || { echo "Error: cppcheck not found. Install with 'brew install cppcheck'."; exit 127; }; \
		cppcheck --enable=warning,style,performance,portability \
		  --std=c++11 --language=c++ --platform=unix64 --inline-suppr \
		  --suppress=missingIncludeSystem \
		  -Iinclude src include; \


.PHONY: all run clean
