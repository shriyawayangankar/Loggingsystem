CC=gcc
CFLAGS=-Wall -Iinclude

all: app

app: src/logger.c src/main.c
	$(CC) $(CFLAGS) src/logger.c src/main.c -o app
	mkdir -p logs

debug: src/logger.c src/main.c
	$(CC) (CFLAGS) -DDEBUG src/logger.c src/main.c -o app_debug
	mkdir -p logs

clean:
	rm -f app app_debug logs/app.logs

run: app
	./app
