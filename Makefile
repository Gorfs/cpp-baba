CC = g++

# change this if SFML is elsewhere
SFML2 = /opt/homebrew/opt/sfml@2

CFLAGS = -std=c++17 -I$(SFML2)/include -Iinclude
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
		  $(wildcard $(SRC)/View/*.cpp)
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

.PHONY: all run clean
