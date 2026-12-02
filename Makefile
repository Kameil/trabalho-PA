CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = game

SRCS = main.c \
       src/ui/interface.c \
       src/ui/itens.c \
       src/ui/ranking.c \
       src/ui/tabuleiro.c \
       src/service/game.c \
       src/service/relatorio.c \
       src/service/save.c \
       src/service/terminal.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
