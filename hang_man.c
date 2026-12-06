// The Game of Hang-Man
// Programed by Joseph F. Mesch
// Designed for ENR304-01: Computer Aided Analysis 
// Started: 5th Nov. 2026
// Completed: 9th Nov. 2026

// include libraries 
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

// define global variables
#define L1 5
#define L2 8
#define L3 12
#define num_words 10
#define max_health 6

// function prototypes
const char *wordsLevel1(void);
const char *wordsLevel2(void);
const char *wordsLevel3(void);
const char *levelChoice(int difficulty);
int randomNum(void);
int showWord(const char * word, bool guessed[]);
void chooseWord(char word[], int difficulty);
void drawHangman(int health);
void openGraphics(void);
void userWins(void);
void userLoss(void);
bool checkGuess(char c, const char *word);

// main function
int main(void)
{
  //variable initilazations
  char name[50];
  int difficulty = 0;
  int health = 0;
  char guess = ' ';
  char word_choice[L3 + 1];
  bool guessed[26] = {false};
  bool correct = false;
	
	// random initilization
  srand(time(NULL));

  // start of game
  openGraphics();
	printf("\n");
	printf("Hello! What is your Name?\n");
  scanf("%s", name);
	
	printf("\n");
	printf("\n");	
	printf("%s, you need to save Max the Marauder by guessing the correct word!\n", name);
	printf("\n");
	printf("\n");
	printf("If you do not guess the correct word, Max will perish and all of UMary will be sad forever.\n");
	printf("\n");
	printf("\n");
	printf("Follow the instructions! Save Max! And Good Luck %s on your escapade!\n", name);
	printf("\n");

  // opening questions
  printf("\n");
	printf("--------------LEVEL---CHOICE------------------\n");
  printf("Level 1 = %d letters, Level 2 = %d letters, Level 3 = %d letters\n", L1, L2, L3);
  printf("\n");
	printf("Hello %s, what level of difficulty would you like to play at\n", name);
  scanf("%d", &difficulty);

	// checks to make sure the level is in the range
  while (difficulty < 1 || difficulty > 3)
  {
    int c = 0;
    while ((c = getchar()) != '\n' && c != EOF) {}
    printf("Please enter a number between 1 and 3\n");
    scanf("%d", &difficulty);
  }
	
	// preparing the game
  printf("\n");
  printf("Choosing word...\n");
  chooseWord(word_choice, difficulty);
  printf("Prepare your mind for guessing...\n");
  printf("\n");

  int length = (int)strlen(word_choice);
  int lettersFound = 0;

  // calls functions for the start of the game to print the hangman graphics
  drawHangman(health);
  lettersFound = showWord(word_choice, guessed);

	// times how long it takes for you to guess the word
	time_t startTime = time(NULL);

  // main game loop
  while (health < max_health && lettersFound < length)
  {
    printf("Enter a letter a-z\n");
    scanf(" %c", &guess);

    // checks to make sure the guess is a letter
    if (guess < 'a' || guess > 'z')
    {
      printf("'%c' is not a letter please try again\n", guess);
      continue;
    }

    // checks wether the guess has been guessed alraedy
    if(guessed[guess - 'a'])
    {
      printf("You have already guessed '%c', please guess again\n", guess);
      continue;
    }

    guessed[guess - 'a'] = true;
		
		// sets function equal to a shorter variable for easier use
    correct = checkGuess(guess, word_choice);

    // checks if the guess was correct or not
    if(correct)
    {
      printf("Your guess is correct!\n");
    }
    else
    {
      printf("Incorrect, '%c' is not in the word\n", guess);
      health++;
    }
		
		// shows the updated graphics after the guess is checked
    drawHangman(health);
		lettersFound = showWord(word_choice, guessed);
  }

	// game ending
  if (lettersFound == length)
  {
		userWins();
		printf("You guessed the word in %d seconds\n", (int)(time(NULL) - startTime));
  	printf("\n");
		printf("\n");
	}
  else
  {
		userLoss();
  }

  return 0;
}

// FUNCTIONS BELOW

// returns a word based on the difficulty you chose at the start
const char *levelChoice(int difficulty)
{
  if (difficulty == 1)
  {
    return wordsLevel1();
  }
  else if (difficulty == 2)
  {
    return wordsLevel2();
  }
  return wordsLevel3();
}

// function calls random
int randomNum(void)
{
  int random = rand() % num_words;
  return random;
}

// chooses word
void chooseWord(char word[], int difficulty)
{
  const char *picked = levelChoice(difficulty);
  strcpy(word, picked);
}

// cheks wether the letters you guessed are in the actual word or not
bool checkGuess(char c, const char *word)
{
  for (int letters = 0; word[letters] != '\0'; letters++)
  {
    if (word[letters] == c)
    {
      return true;
    }
  }

  return false;
}

// arrays full of words, which are choosen at random
const char *wordsLevel1(void)
{
  static const char words1[num_words][L1 + 1] = {"horse", "usual", "hello", "steak", "phone",
                          "water", "handy", "linux", "print", "brick"};
  return words1[randomNum()];
}

const char *wordsLevel2(void)
{
  static const char words2[num_words][L2 + 1] = {"umbrella", "firewood", "notebook", "computer", "football",
                                      "birthday", "sunlight", "bracelet", "mountain", "sandwich"};
  return words2[randomNum()];
}

const char *wordsLevel3(void)
{
  static const char words3[num_words][L3 + 1] = {"conversation", "championship", "organization", "intelligence", "construction",
                                      "encyclopedia", "unbelievable", "architecture", "transmission", "magnetometer"};
  return words3[randomNum()];
}

// shows letters you guess in the actual word
int showWord(const char *word, bool guessed[])
{
  int lettersFound = 0;

  for (int letters = 0; word[letters] != '\0'; letters++)
  {
    if (guessed[word[letters] - 'a'])
    {
			// took this bit from the wordle game
      printf("\x1b[32m%c\x1b[0m ", word[letters]);
      lettersFound++;
    }
    else
    {
      printf("_ ");
    }
  }
  printf("\n");
  return lettersFound;
}

// draws the ascci art based on the health you are at
void drawHangman(int health)
{
	// empty character variables
  char head = ' ';
  char body = ' ';
  char left_arm = ' ';
  char right_arm = ' ';
  char left_leg = ' ';
  char right_leg = ' ';
	
	// if logic sets variables equal to the correct character based on the level of health
  if (health >= 1) { head = 'O'; }
  if (health >= 2) { body = '|'; }
  if (health >= 3) { left_arm = '/'; }
  if (health >= 4) { right_arm = '\\'; }
  if (health >= 5) { left_leg = '/'; }
  if (health >= 6) { right_leg = '\\'; }

	// prints out the actual ascci art
  printf("________________________________________________________________________\n");
  printf("                                                                        \n");
  printf("         --------         \n");
  printf("         |      |         \n");
  printf("         |      %c        \n", head);
  printf("        /|\\    %c%c%c    \n", left_arm, body, right_arm);
  printf("       / | \\   %c %c     \n", left_leg, right_leg);
  printf("      /  |  \\            \n");
  printf("--------------------------\n");
  printf("________________________________________________________________________\n");

}
void openGraphics(void)
{
  printf("____________________________________________________________________________________________________________________________________________________\n");
  printf("                                                                                                                                                    \n");
	printf(" |               |            /\\            |\\          |     /---------\\         |\\            /|            /\\            |\\          |     \n");
	printf(" |               |           /  \\           | \\         |    /           \\        | \\          / |           /  \\           | \\         |     \n");
	printf(" |               |          /    \\          |  \\        |   /             \\       |  \\        /  |          /    \\          |  \\        |     \n");
	printf(" |               |         /      \\         |   \\       |  /                       |   \\      /   |         /      \\         |   \\       |     \n");
	printf(" |               |        /        \\        |    \\      |  |                       |    \\    /    |        /        \\        |    \\      |     \n");
	printf(" |---------------|       /          \\       |     \\     |  |                       |     \\  /     |       /          \\       |     \\     |     \n");
	printf(" |               |      /------------\\      |      \\    |  |         ------|       |      \\/      |      /------------\\      |      \\    |     \n");
	printf(" |               |     /              \\     |       \\   |  \\              |       |               |     /              \\     |       \\   |     \n");
	printf(" |               |    /                \\    |        \\  |   \\             |       |               |    /                \\    |        \\  |     \n");
	printf(" |               |   /                  \\   |         \\ |    \\           /        |               |   /                  \\   |         \\ |     \n");
	printf(" |               |  /                    \\  |          \\|     \\---------/         |               |  /                    \\  |          \\|     \n");
  printf("____________________________________________________________________________________________________________________________________________________\n");
}

void userWins(void)
{
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
  printf("____________________________________________________________________________________________________________________________________________________\n");
  printf("                                                                                                                                                    \n");
	printf(" \\          /    /-----------\\    |                |     \\                                   /   ----------------  |\\          |    |   |   |   \n");
	printf("  \\        /    /             \\   |                |      \\                                 /           |          | \\         |    |   |   |   \n");
	printf("   \\      /    /               \\  |                |       \\                               /            |          |  \\        |    |   |   |   \n");
	printf("    \\    /    	|                |  |                |        \\                             /             |          |   \\       |    |   |   |   \n");
	printf("     \\  /      |                |  |                |         \\            /\\            /              |          |    \\      |    |   |   |   \n");
	printf("      \\/       |                |  |                |          \\          /  \\          /               |          |     \\     |    |   |   |   \n");
	printf("       |        |                |  |                |           \\        /    \\        /                |          |      \\    |    |   |   |   \n");
	printf("       |        |                |  \\               /            \\      /      \\      /                 |          |       \\   |    |   |   |   \n");
	printf("       |        \\               /   \\             /              \\    /        \\    /                  |          |        \\  |    |   |   |   \n");
	printf("       |         \\             /     \\           /                \\  /          \\  /                   |          |         \\ |                \n");
	printf("       |          \\-----------/       \\_________/                  \\/            \\/             ----------------  |          \\|    O   O   O   \n");
  printf("____________________________________________________________________________________________________________________________________________________\n");
	printf("                                                                                                                                                    \n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
}

void userLoss(void)
{
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
  printf("____________________________________________________________________________________________________________________________________________________\n");
  printf("                                                                                                                                                    \n");
	printf(" \\          /    /-----------\\    |                |     |                  /-----------\\      ------------   ------------     |                 \n");
	printf("  \\        /    /             \\   |                |     |                 /             \\     |              |                |                 \n");
	printf("   \\      /    /               \\  |                |     |                /               \\    |              |                |                 \n");
	printf("    \\    /    	|                |  |                |     |                |                |    |              |                |                 \n");
	printf("     \\  /      |                |  |                |     |                |                |    |              |                |                 \n");
	printf("      \\/       |                |  |                |     |                |                |    |----------    |--------        |                 \n");
	printf("       |        |                |  |                |     |                |                |               |   |                |                 \n");
	printf("       |        |                |  \\               /     |                |                |               |   |                |                 \n");
	printf("       |        \\               /   \\             /      |                \\               /               |   |                |                 \n");
	printf("       |         \\             /     \\           /       |                 \\             /                |   |                                  \n");
	printf("       |          \\-----------/       \\_________/        |_____________     \\-----------/      -----------|   |-----------     O                 \n");
  printf("____________________________________________________________________________________________________________________________________________________\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\n");
}
