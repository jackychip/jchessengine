BREW_PREFIX := $(shell brew --prefix)

TARGET = chess
CC = clang
CFLAGS = -Wall -Wextra -std=c99 -I$(BREW_PREFIX)/include
LDFLAGS = -L$(BREW_PREFIX)/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit

SRC = main.c board.c graphics.c rules.c perft.c search.c eval.c selfplay.c zobrist.c tt.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
