.PHONY: Blackjack
Blackjack: bin/Blackjack

bin/Blackjack: obj/deck.o obj/blackjack.o
	gcc -Wall -std=c99 -o bin/Blackjack obj/deck.o obj/blackjack.o

obj/deck.o: Deck_Function/deck.c
	gcc -Wall -std=c99 -c Deck_Function/deck.c -o obj/deck.o

obj/blackjack.o: Games/blackjack.c
	gcc -Wall -std=c99 -c Games/blackjack.c -o obj/blackjack.o

clean:
	rm -f obj/*
cleaner:
	rm -f obj/* bin/*