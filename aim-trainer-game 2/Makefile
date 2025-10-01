CC = clang
CFLAGS = $(shell pkg-config --cflags raylib)
LDFLAGS = $(shell pkg-config --libs raylib)

SRC = main.c game.c particles.c utils.c

all: clickgame

clickgame: $(SRC)
	$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

.PHONY: clean

clean:
	@rm -f clickgame *.o
