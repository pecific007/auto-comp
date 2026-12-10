CC=gcc
CFLAGS=-Wextra -Wall -Wpedantic -Wshadow -g
SRC=*.c
OUT=auto-comp

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)
