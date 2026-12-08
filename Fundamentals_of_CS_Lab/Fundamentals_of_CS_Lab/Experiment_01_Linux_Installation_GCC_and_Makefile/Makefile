CC = gcc
CFLAGS = -Wall -g
OUT = main_app

all: $(OUT)

$(OUT): main.c
	$(CC) $(CFLAGS) main.c -o $(OUT)

run: $(OUT)
	./$(OUT)

clean:
	rm -f $(OUT)
