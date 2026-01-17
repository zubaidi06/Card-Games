#ifndef _HEADER_H_
#define _HEADER_H_

#define RED 	"\e[0;31m"
#define GREEN 	"\e[0;32m"
#define BLUE	"\e[0;34m"
#define YELLOW  "\e[0;33m"

#define RESET 	"\e[0m"


#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
		SPADES,
		DIAMONDS,
		CLUBS,
		HEARTS
} Suit;

typedef enum {
	ACE = 1,
	TWO,
	THREE,
	FOUR,
	FIVE,
	SIX,
	SEVEN,
	EIGHT,
	NINE,
	TEN,
	JACK,
	QUEEN,
	KING
} Value;

typedef struct{
	Suit suit;
	Value value;
} Deck;

Deck* createDeck(int* DECKSIZE);
void insertJokers(Deck* deck);
void printDeck(Deck* deck, int DECKSIZE);
void shuffleDeck(Deck* deck, int DECKSIZE);
void destroyDeck(Deck* deck);
const char* toSuit(Suit suit);
const char* toValue(Value value);
Deck drawCard(Deck* deck, int index);
void setupBlackjack(Deck* deck, int DECKSIZE);
void deal(int* deckIndex, int* arrayIndex, int DECKSIZE, int* totalOne, int* totalEleven, int playerType, Deck* currentDeck, Deck* deck, bool* lost, bool* won, bool* blackjack, bool* draw);


#endif