// Knockoff of the popular game Wordle
// Joseph Mesch
// 11/03/26

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h> // must include this for boolian values

//global variable definitions
#define L 5
#define T 6

bool inWord(char c, char * guess) // function prototype that return a true or false value
{
	bool found = false; 

	for (int l = 0; l < L; l ++)
	{
		if ( c == *guess )
		{
			found = true;
		}		
		guess++;
	}
	return found;
}

//int randWord(char )

int main(void)
{
	srand(time(NULL)); //random number generator
	int random = rand() % 10; //limits random number to the size of the array

	//array of 5 letter words
	char dict[10][L]= { "horse", "apple", "peach",
											"begin" "shark", "quiet",
											"quite", "usual", "mouse", "ninja"};
	char word[L] = "";
	
	for (int l = 0; l < L; l++)
	{
		word[l] = dict[random][l];
	}

	char guess[L] = "houes";
	char buffer[128] = "";
	int guessCount = 0;

	while (guessCount < T)
	{
		guessCount++; //limits your number of guess
		
		printf("Enter a %d letter word: ", L); //takes input
		scanf("%s", buffer);
	
		//checks the guess to a limiting number of characters 128
		for (int i = 0; i < L; i++)
		{
			guess[i] = buffer[i];
		}
	
		for (int l = 0; l < L; l++) //runs through all the leters in the word
		{
			if ( word[l] == guess[l] ) //checks the guessed word versus the actual word
			{
				printf("\x1b[32m%c\x1b[0m", word[l]);	//prints the correct letters in green
			}
			else if (inWord(guess[l], word)) 	
			{
				printf("\x1b[33m%c\x1b[0m", guess[l]);	//prints the correct letters in green			
			}
			else
			{
				printf("%c",  '_');	//prints a underscore for all incorect letters
			}
		}
		printf("\n");
	}
	return 0;
}
