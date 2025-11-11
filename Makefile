CC = g++

# Détection OS et configuration SFML
ifeq ($(OS),Windows_NT)
    # Windows (MSYS2)
    SFML_INCLUDE =
    SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system
    EXE_EXT = .exe
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        # macOS (Homebrew)
        SFML2 = /opt/homebrew/opt/sfml@2
        SFML_INCLUDE = -I$(SFML2)/include
        SFML_LIBS = -L$(SFML2)/lib -lsfml-graphics -lsfml-window -lsfml-system -Wl,-rpath,$(SFML2)/lib
        EXE_EXT =
    else
        # Linux
        SFML_INCLUDE =
        SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system
        EXE_EXT =
    endif
endif

CFLAGS = -std=c++17 $(SFML_INCLUDE) -Iinclude
LIBS   = $(SFML_LIBS)

SRC = src
BIN = bin
OUT = app$(EXE_EXT)

# grab all cpp files automatically
SOURCES = $(wildcard $(SRC)/*.cpp) \
          $(wildcard $(SRC)/UI/*.cpp) \
          $(wildcard $(SRC)/Model/*.cpp) \
          $(wildcard $(SRC)/Controller/*.cpp)
OBJECTS = $(patsubst $(SRC)/%.cpp,$(BIN)/%.o,$(SOURCES))

all: $(OUT)

$(OUT): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(BIN)/%.o: $(SRC)/%.cpp
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(OUT)
	./$(OUT)
clean:
	rm -rf $(BIN) $(OUT)
