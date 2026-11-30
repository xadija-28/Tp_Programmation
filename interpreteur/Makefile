# Fichier  : Makefile
# Objectif : Compiler l'interpréteur de commandes (TP3 à TP5)
# Auteurs  : BA Khadidiatou, MBAYE
#
# Utilisation (depuis interpreteur) :
#   make        compile l'interpréteur (gcc -Wall -Wextra -O2)
#   make run    compile puis lance l'interpréteur
#   make debug  recompile avec -ggdb3 -O0, pour utiliser gdb
#   make clean  supprime les fichiers .o et l'exécutable

CC      = gcc
CFLAGS  = -Wall -Wextra -O2
LDLIBS  = -lm

EXEC    = interpreteur
SOURCES = $(wildcard *.c)
OBJETS  = $(SOURCES:.c=.o)
ENTETES = $(wildcard *.h)

all: $(EXEC)

$(EXEC): $(OBJETS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c $(ENTETES)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

debug: CFLAGS = -Wall -Wextra -ggdb3 -O0
debug: clean $(EXEC)

clean:
	rm -f $(OBJETS) $(EXEC)

.PHONY: all run debug clean
