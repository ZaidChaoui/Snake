CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
OBJ = main.o menu.o game.o snake.o queue.o files.o input.o

#construire le jeu.
all: snake

#relie tous les .o en un executable.
snake: $(OBJ)
	$(CC) $(CFLAGS) -o snake $(OBJ)

# Compilation de chaque module.
main.o: src/main.c include/menu.h include/game.h
	$(CC) $(CFLAGS) -c src/main.c

menu.o: src/menu.c include/menu.h include/files.h include/input.h
	$(CC) $(CFLAGS) -c src/menu.c

game.o: src/game.c include/game.h include/snake.h include/queue.h include/input.h include/files.h
	$(CC) $(CFLAGS) -c src/game.c

snake.o: src/snake.c include/snake.h
	$(CC) $(CFLAGS) -c src/snake.c

queue.o: src/queue.c include/queue.h include/snake.h
	$(CC) $(CFLAGS) -c src/queue.c

files.o: src/files.c include/files.h include/game.h include/snake.h
	$(CC) $(CFLAGS) -c src/files.c

input.o: src/input.c include/input.h
	$(CC) $(CFLAGS) -c src/input.c

# Nettoyage : supprime les .o et l'executable.
clean:
	rm -f $(OBJ) snake
