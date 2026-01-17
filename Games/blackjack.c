#include "../inc/header.h"

void setupBlackjack(Deck* deck, int DECKSIZE){

	int index = 0;
	Deck* playerDeck = (Deck*)malloc(sizeof(Deck) * DECKSIZE);
	Deck* dealerDeck = (Deck*)malloc(sizeof(Deck) * DECKSIZE);
	bool lost = false;
	bool won = false;
	bool blackjack = false;
	bool draw = false;
	
	//initialize values to -2 so printCard stops at cards we don't want to print
	for(int i = 0; i < DECKSIZE; i++){
		playerDeck[i].value = -2;
		dealerDeck[i].value = -2;
	}
	
	//deal player's cards
	int playerIndex = 0;
	int playerTotalOne = 0;
	int playerTotalEleven = 0;
	printf("____________________________________________________\n");
	deal(&index, &playerIndex, DECKSIZE, &playerTotalOne, &playerTotalEleven, 1, playerDeck, deck, &lost, &won, &blackjack, &draw);
	if(lost) return;
	if(won) return;
	if(draw) return;

	//dealer plays
	int dealerIndex = 0;
	int dealerTotalOne = 0;
	int dealerTotalEleven = 0;
	printf("____________________________________________________\n");
	deal(&index, &dealerIndex, DECKSIZE, &dealerTotalOne, &dealerTotalEleven, 0, dealerDeck, deck, &lost, &won, &blackjack, &draw);
	if(lost) return;
	if(won) return;
	if(draw) return;
	
	if((blackjack) && (dealerTotalOne != 21 || dealerTotalEleven != 21)){
		printf(GREEN "\nYOU WIN\n" RESET);
		won = true;
		return;
	}
	int dealerHighest = 0;
	int playerHighest = 0;
	dealerHighest = dealerTotalEleven > 21? dealerTotalOne : dealerTotalEleven;
	playerHighest = playerTotalEleven > 21? playerTotalOne : playerTotalEleven;
	
	if(dealerHighest == playerHighest){
		printf(YELLOW "\nDRAW\n" RESET);
		draw = true;
		return;
	}
	if(dealerHighest > playerHighest){
		printf(RED "\nYOU LOSE\n" RESET);
		lost = true;
		return;
	}
	printf(GREEN "\nYOU WIN\n" RESET);
	won = true;
	return;
	
}

void deal(int* deckIndex, int* arrayIndex, int DECKSIZE, int* totalOne, int* totalEleven, int playerType, Deck* currentDeck, Deck* deck, bool* lost, bool* won, bool* blackjack, bool* draw){
	
	while(1){
		//ask to hit or stand if not first card dealt, only if playerType is player not dealer
		if(*totalOne!=0 && playerType == 1){
			printf("\nHit or stand? (h/s)\n");
			char hs;
			scanf(" %c", &hs);
			if(hs=='s'){
				break;
			}
		}
		//draw card, add up values
		Deck card = drawCard(deck, *deckIndex);
			printf("Drew %s of %s...\n", toValue(card.value), toSuit(card.suit));
		if(card.value > 10) card.value = 10;
		*totalOne += card.value;
		*totalEleven += card.value;
		if(card.value == ACE) *totalEleven += 10;
		currentDeck[*arrayIndex].value = card.value;
		currentDeck[*arrayIndex].suit = card.suit;
		(*arrayIndex)++;
		(*deckIndex)++;
		if(playerType==1){
			if(*totalEleven > 21){
				printf("Your total is %d\n", *totalOne);
			}else if(*totalEleven == 21){
				printf("BLACKJACK!\n");
			}
			else if(*totalOne != *totalEleven){
				printf("Your total is %d/%d\n", *totalOne, *totalEleven);
			}
			else{
				printf("Your total is %d\n", *totalOne);
			}
			printf("Your deck: \n\n");
			printDeck(currentDeck, DECKSIZE);
			printf("\n");
		}
		else if(playerType==0){
			if(*totalEleven > 21){
				printf("Dealer's total is %d\n", *totalOne);
			}else if(*totalEleven == 21){
				printf("Dealer's got blackjack.\n");
			}
			else if(*totalOne != *totalEleven){
				printf("Dealer's total is %d/%d\n", *totalOne, *totalEleven);
			}
			else{
				printf("Dealer's total is %d\n", *totalOne);
			}
			printf("Dealer's deck: \n\n");
			printDeck(currentDeck, DECKSIZE);
			printf("\n");
		}
		
		//instant lose on 21
		if(*totalOne > 21){
			printf("player is %d\n", playerType);
			if(playerType == 1){
				printf(RED "\nYOU LOSE\n" RESET);
				*lost = true;
				return;
				}else{
					printf(GREEN "\nYOU WIN\n" RESET);
					//printf("did we
					*won = true;
					return;
				
				}
		}
		if(*totalOne == 21 || *totalEleven == 21){
			if(playerType == 1){
				*blackjack = true;
				return;
			}
			else if(playerType == 0){
				if(*blackjack){
					printf(YELLOW "\nDRAW\n" RESET);
					return;
				}else{
					printf(RED "\nYOU LOSE\n" RESET);
					*lost = true;
					return;
				}
			}
		}
		//dealer stops at 17 or higher
		if(playerType == 0 && *totalOne >= 17) break;
	}
}
