CC       = gcc
CFLAGS   = -std=c99 -g -O0 -Wall

all      : bin/shell
bin/shell: main.o lexer.o parser.o
	$(CC) $^ -o $@
main.o   : main.c
	$(CC) -c $(CFLAGS) $<
lexer.o  : lexer.c
	$(CC) -c $(CFLAGS) $<
parser.o : parser.c
	$(CC) -c $(CFLAGS) $<

clean    :
	rm -rf *.o
