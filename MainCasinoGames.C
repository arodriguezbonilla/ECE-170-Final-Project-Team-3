// Final Project
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void DrawCard();
double BlackJack(double total, double bet);
double Slots(double balance, double bet);

int Card[2];
int PlayerCards[11][2];
int DealerCards[11][2];
double Total;
double Bet;
int ChoiceMain = 0;

void main() {
	srand(time(NULL));

	// Pull their total from file
	FILE* file = fopen("Total.txt", "r");
	if (file == NULL) {
		printf("No file found, total is set to $5000\n\n");
		Total = 5000;
	}

	if (fscanf(file, "%lf", &Total) == 1) {
		printf("File was read, total: %.2lf\n\n", Total);
	}
	else {
		printf("Failed to read value, total is set to $5000\n\n");
		Total = 5000;
	}

	fclose(file);


	while (ChoiceMain != 3) {
		printf("Would you like to play Blackjack or Slots? (1, 2, 3 to quit)?\n");
		scanf("%d", &ChoiceMain);

		if (ChoiceMain == 1 || ChoiceMain == 2) {
			printf("How much money would you like to bet?\n");
			scanf("%lf", &Bet);
		}
		
		if (Bet < 0)
			Bet *= -1;

		if (Bet == 0)
			Bet = 1;

		if (Bet > Total)
			Bet = Total;


		if (ChoiceMain == 1)
			Total = BlackJack(Total, Bet);
		else if (ChoiceMain == 2)
			Total = Slots(Total, Bet);
	}

	file = fopen("Total.txt", "w");
	fprintf(file, "%.2lf\n", Total);
	fclose(file);
	// Update their total to the file

}

double BlackJack(double total, double bet) {
	int choice;
	int hit = 1;
	int stay = 0;
	int bust = 0;
	int sum = 0;
	const char* NumToCard[] = { "Clubs", "Spades", "Hearts", "Diamonds" };

	for (int i = 0; i <= 10; i++) {
		DrawCard();
		PlayerCards[i][0] = Card[0];
		PlayerCards[i][1] = Card[1];
	}
	// All player cards are predetermined

	for (int i = 0; i <= 10; i++) {
		DrawCard();
		DealerCards[i][0] = Card[0];
		DealerCards[i][1] = Card[1];
	}
	// All dealer cards are predetermined

	printf("\nTotal:\n$%.2lf\n\nCards:\n%d of %s\n%d of %s\n", total, PlayerCards[0][1], NumToCard[PlayerCards[0][0]], PlayerCards[1][1], NumToCard[PlayerCards[1][0]]);
	printf("\nThe dealer's revealed card reads:\n%d of %s\n", DealerCards[0][1], NumToCard[DealerCards[0][0]]);
	printf("\nDo you want to HIT or STAY? (1, 2)\n");
	scanf("%d", &choice);
	// Telling user their cards
	// The user chooses whether to hit or stay

	while (choice == 1 && hit <= 10) {
		hit++;
		sum = 0;

		printf("\nNew card:\n%d of %s\n", PlayerCards[hit][1], NumToCard[PlayerCards[hit][0]]);

		for (int i = 0; i <= hit; i++) {
			sum += PlayerCards[i][1];
		}



		if (sum > 21) {
			total -= bet;
			printf("\nBUST\nNew total: $%.2lf\n", total);
			return total;
		}


		printf("\nCards:\n");

		for (int i = 0; i <= hit; i++)
			printf("%d of %s\n", PlayerCards[i][1], NumToCard[PlayerCards[i][0]]);

		printf("\nWould you like to HIT or STAY? (1, 2)\n");
		scanf("%d", &choice);
	}
	// Player choice loop

	int sumDealer = 0;
	int sumIndex = 0;

	printf("\nThe dealer's card is revealed and they start drawing...\n");

	while (sumDealer < 17) {
		printf("%d of %s\n", DealerCards[sumIndex][1], NumToCard[DealerCards[sumIndex][0]]);

		if (sumDealer += DealerCards[sumIndex][1] < 17)
			sumDealer += DealerCards[sumIndex][1];

		sumIndex++;
	}
	// Dealer loop

	if (sumDealer > 21) {
		total += bet;
		printf("\nThe dealer BUSTED\nNew total: $%.2lf\n\n", total);
		return total;
	}

	if (sum > sumDealer) {
		total += bet;
		printf("\nYou have won through higher sum\nNew total: $%.2lf\n\n", total);
		return total;
	}

	if (sum < sumDealer) {
		total -= bet;
		printf("\nThe dealer has won through higher sum\nNew total: $%.2lf\n\n", total);
		return total;
	}

	if (sum == sumDealer) {
		printf("\nBoth you and the dealer have the same sum, no contest\nNo total change: $%.2lf\n\n", total);
		return total;
	}






	//while (choice == 1 && hit <= 10);
	// First Round




}

void DrawCard() {
	Card[0] = rand() % 4;
	Card[1] = rand() % 10 + 1;

}
// This function will draw a card and place it into
// the card variable
// End of blackjack code


double Slots(double balance, double bet) {
	// random number generator 
	srand(time(NULL));

	printf("\nSLOT MACHINE \n");
	printf("Starting Balance: $%.2lf\n", balance);

	// Check if bet is valid using if-else 
	if (bet <= 0) {
		printf("Invalid bet! Bet must be greater than $0.\n");
	}
	else if (bet > balance) {
		printf("Invalid bet! You do not have enough money.\n");
	}
	else {
		// Deduct bet from balance 
		balance = balance - bet;

		// Spin 3 numbers (1 to 7) 
		int s1 = (rand() % 7) + 1;
		int s2 = (rand() % 7) + 1;
		int s3 = (rand() % 7) + 1;

		printf("\nResult: [ %d ] [ %d ] [ %d ]\n", s1, s2, s3);

		// Determine payout using basic if-else 
		if (s1 == 7 && s2 == 7 && s3 == 7) {
			printf("JACKPOT! Three 7s!\n");
			balance = balance + (bet * 10);
		}
		else if (s1 == s2 && s2 == s3) {
			printf("WINNER! Three matching numbers!\n");
			balance = balance + (bet * 5);
		}
		else if (s1 == s2 || s1 == s3 || s2 == s3) {
			printf("WINNER! Two matching numbers!\n");
			balance = balance + (bet * 2);
		}
		else {
			printf("Sorry, you lose.\n");
		}

		printf("New Balance: $%.2lf\n\n", balance);
		return balance;
	}

}
