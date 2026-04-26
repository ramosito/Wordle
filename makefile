wordle: wordle.o dictionary.o logic.o ui.o
	gcc wordle.o dictionary.o logic.o ui.o  -o wordle -lncurses

wordle.o: wordle.c
	gcc -c wordle.c -o wordle.o


dictionary.o: dictionary/dictionary.c dictionary/dictionary.h
	gcc -c dictionary/dictionary.c -o dictionary.o


logic.o: logic/logic.c logic/logic.h
	gcc -c logic/logic.c -o logic.o


ui.o: ui/ui.c ui/ui.h
	gcc -c ui/ui.c -o ui.o


