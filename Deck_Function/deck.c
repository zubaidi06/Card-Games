#include "../inc/header.h"

int main(){
	int DECKSIZE = -1;
	//first we'll create a fresh deck
	Deck* myDeck = createDeck(&DECKSIZE);
	if(!myDeck){
		printf("malloc failed\n");
		return -1;
	}
	if(! ((DECKSIZE == 52) || (DECKSIZE == 54)) ) printf("DECKSIZE FAILED\n");
//	printDeck(myDeck, DECKSIZE);
	//then we shuffle it randomly

//	printf("deck after shuffling is...\n");
//	printDeck(myDeck, DECKSIZE);
//	printf("\n\n");
	//pass to game function
	bool continueGame = false;
	do{
		printf("Shuffling deck...\n\n");
		shuffleDeck(myDeck, DECKSIZE);
		setupBlackjack(myDeck, DECKSIZE);
		printf("Play again? (y/n)\n");
		char ch;
		scanf(" %c", &ch);
		continueGame = false;
		if(ch=='y') continueGame = true;
	}while(continueGame);
	//for memory leaks
	printf("\nThanks for playing!");
	destroyDeck(myDeck);
}

Deck* createDeck(int* DECKSIZE){
	
//	char jokers;
//	printf("Remove jokers? (y/n)\n");
//	scanf(" %c", &jokers);
//
//	*DECKSIZE = jokers == 'y' ? 52 : 54;
	*DECKSIZE = 52;
	Deck* deck = (Deck*)malloc(sizeof(Deck) * (*DECKSIZE));
	if(!deck){
		return NULL;
	}
	int count = 0;
	for(int i = 0; i < 4; i++){
		if(i<2){
			for(int j = 1; j <= 13; j++){
				deck[count].value = j;
				deck[count].suit = i;
				count++;
			}
		}else{
			for(int j = 13; j > 0; j--){
				deck[count].value = j;
				deck[count].suit = i;
				count++;
			}
		}
	}
		
	if(*DECKSIZE==54) insertJokers(deck);
	return deck;
}

void insertJokers(Deck* deck){
	for(int i = 51; i >= 0; i--){
		deck[i+2] = deck[i];
	}
	deck[0].value = -1;
	deck[1].value = -1;
}

void printDeck(Deck* deck, int DECKSIZE){
	for(int i = 0; i < DECKSIZE; i++){
		if(deck[i].value == -1) printf("%d. JOKER\n", i);
		if(deck[i].value == -2) break;
		else{
			if(i==0){
				printf("%s of %s", toValue(deck[i].value), toSuit(deck[i].suit));
			}
			else{
				printf(", %s of %s", toValue(deck[i].value), toSuit(deck[i].suit));
			}
		}
	}
}

void shuffleDeck(Deck* deck, int DECKSIZE){
	srand(time(NULL));
	for(int i = 0; i < DECKSIZE; i++){
		Deck card = deck[i];
		int randomIndex = rand() % ((DECKSIZE-1) + 1 - 0) + 0;
		deck[i] = deck[randomIndex];
		deck[randomIndex] = card;
	}
}

const char* toSuit(Suit suit){
	switch(suit){
		case SPADES:
			return "Spades";
			break;
		case DIAMONDS:
			return "Diamonds";
			break;
		case CLUBS:
			return "Clubs";
			break;
		case HEARTS:
			return "Hearts";
			break;
		default:
			return NULL;
	}

}

const char* toValue(Value value){
	switch(value){
		case ACE:
			return "Ace";
			break;
		case TWO:
			return "Two";
			break;
		case THREE:
			return "Three";
			break;
		case FOUR:
			return "Four";
			break;
		case FIVE:
			return "Five";
			break;
		case SIX:
			return "Six";
			break;
		case SEVEN:
			return "Seven";
			break;
		case EIGHT:
			return "Eight";
			break;
		case NINE:
			return "Nine";
			break;
		case TEN:
			return "Ten";
			break;
		case JACK:
			return "Jack";
			break;
		case QUEEN:
			return "Queen";
			break;
		case KING:
			return "King";
			break;
		default:
			return NULL;
	}
}

void destroyDeck(Deck* deck){
	free(deck);
}

Deck drawCard(Deck* deck, int index){
	Deck card = deck[index];
	return card;
}