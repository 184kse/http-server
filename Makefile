CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
SRC = src/main.c src/server.c
OUT = http-server

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)