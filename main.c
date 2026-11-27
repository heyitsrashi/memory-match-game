
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define SIZE 4
#define TOTAL_PAIRS 8

// Function declarations
void initializeBoard(int numbers[SIZE][SIZE]);
void displayBoard(int numbers[SIZE][SIZE],
                  bool matched[SIZE][SIZE],
                  bool revealed[SIZE][SIZE]);

int readNumber(const char *message, int min, int max);

int selectCell(bool matched[SIZE][SIZE], int firstCell);

void playGame();

void waitForEnter();

void clearScreen();


// Clear terminal screen
void clearScreen()
{
    printf("\033[2J\033[H");
}


// Wait for user to press Enter
void waitForEnter()
{
    printf("\nPress Enter to continue...");
    char line[100];
    fgets(line, sizeof(line), stdin);
}


// Read and validate an integer
int readNumber(const char *message, int min, int max)
{
    char line[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            exit(0);
        }

        errno = 0;
        value = strtol(line, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end != line && *end == '\0' &&
            errno != ERANGE && value >= min && value <= max)
        {
            return (int)value;
        }

        printf("Invalid input! Enter a number between %d and %d.\n",
               min, max);
    }
}


// Initialize and randomly shuffle the board
void initializeBoard(int numbers[SIZE][SIZE])
{
    int temp[SIZE * SIZE];

    // Create pairs of numbers
    for (int i = 0; i < TOTAL_PAIRS; i++)
    {
        temp[i * 2] = i + 1;
        temp[i * 2 + 1] = i + 1;
    }

    // Randomly shuffle numbers
    for (int i = SIZE * SIZE - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int swap = temp[i];
        temp[i] = temp[j];
        temp[j] = swap;
    }

    // Store shuffled numbers in 2D array
    int k = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            numbers[i][j] = temp[k++];
        }
    }
}


// Display the game board
void displayBoard(int numbers[SIZE][SIZE],
                  bool matched[SIZE][SIZE],
                  bool revealed[SIZE][SIZE])
{
    printf("\n       MEMORY MATCH GAME\n\n");

    printf("       ");

    for (int j = 0; j < SIZE; j++)
    {
        printf("  C%d  ", j + 1);
    }

    printf("\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf("R%d     ", i + 1);

        for (int j = 0; j < SIZE; j++)
        {
            if (matched[i][j] || revealed[i][j])
            {
                printf("  %2d  ", numbers[i][j]);
            }
            else
            {
                printf("  **  ");
            }
        }

        printf("\n\n");
    }

    printf("** = Hidden number\n");
}


// Select a cell from the board
int selectCell(bool matched[SIZE][SIZE], int firstCell)
{
    int cell;

    while (1)
    {
        cell = readNumber(
            "Choose a cell (1-16): ", 1, SIZE * SIZE
        );

        int row = (cell - 1) / SIZE;
        int col = (cell - 1) % SIZE;

        // Check whether cell is already matched
        if (matched[row][col])
        {
            printf("This cell is already matched! Try again.\n");
        }
        else if (cell == firstCell)
        {
            printf("You already selected this cell! Choose another.\n");
        }
        else
        {
            return cell;
        }
    }
}


// Main game function
void playGame()
{
    int numbers[SIZE][SIZE];

    bool matched[SIZE][SIZE] = {false};
    bool revealed[SIZE][SIZE] = {false};

    int moves = 0;
    int score = 0;
    int pairsFound = 0;

    // Generate a random board
    initializeBoard(numbers);

    printf("\n=================================\n");
    printf("       WELCOME TO MEMORY MATCH\n");
    printf("=================================\n");

    printf("\nInstructions:\n");
    printf("1. Select two cells in each turn.\n");
    printf("2. If numbers match, the pair stays visible.\n");
    printf("3. If numbers do not match, they will be hidden.\n");
    printf("4. Find all 8 pairs to win!\n");

    printf("\nScoring: 10 points for every matching pair.\n");

    waitForEnter();

    // Continue until all pairs are found
    while (pairsFound < TOTAL_PAIRS)
    {
        clearScreen();

        displayBoard(numbers, matched, revealed);

        printf("\nPairs found: %d/%d", pairsFound, TOTAL_PAIRS);
        printf("\nMoves: %d", moves);
        printf("\nScore: %d\n\n", score);

        // First selection
        printf("--- First Selection ---\n");

        int first = selectCell(matched, -1);

        int row1 = (first - 1) / SIZE;
        int col1 = (first - 1) % SIZE;

        revealed[row1][col1] = true;

        clearScreen();

        displayBoard(numbers, matched, revealed);

        // Second selection
        printf("\n--- Second Selection ---\n");

        int second = selectCell(matched, first);

        int row2 = (second - 1) / SIZE;
        int col2 = (second - 1) % SIZE;

        revealed[row2][col2] = true;

        clearScreen();

        displayBoard(numbers, matched, revealed);

        moves++;

        // Check whether the numbers match
        if (numbers[row1][col1] == numbers[row2][col2])
        {
            matched[row1][col1] = true;
            matched[row2][col2] = true;

            pairsFound++;
            score += 10;

            printf("\nCongratulations! You found a matching pair!\n");
        }
        else
        {
            printf("\nSorry! The numbers do not match.\n");

            printf("Remember their positions!\n");

            waitForEnter();

            // Hide both numbers again
            revealed[row1][col1] = false;
            revealed[row2][col2] = false;
        }

        if (pairsFound < TOTAL_PAIRS)
        {
            waitForEnter();
        }
    }

    // Final result
    clearScreen();

    printf("\n=================================\n");
    printf("          YOU WON!\n");
    printf("=================================\n");

    displayBoard(numbers, matched, revealed);

    printf("\nAll 8 pairs have been found!\n");

    printf("\n========== FINAL RESULT ==========\n");

    printf("Total Moves : %d\n", moves);
    printf("Final Score : %d / 80\n", score);
    printf("Pairs Found : %d / 8\n", pairsFound);

    printf("\nMinimum possible moves: 8\n");

    if (moves == TOTAL_PAIRS)
    {
        printf("Perfect game! You completed it in minimum moves!\n");
    }
    else
    {
        printf("Good job! Try again to improve your moves.\n");
    }

    printf("=================================\n");
}


// Main function
int main()
{
    srand((unsigned int)time(NULL));

    char choice[100];

    do
    {
        playGame();

        printf("\nDo you want to play again? (y/n): ");

        if (fgets(choice, sizeof(choice), stdin) == NULL)
        {
            break;
        }

    }
    while (choice[0] == 'y' || choice[0] == 'Y');

    printf("\nThank you for playing Memory Match!\n");

    return 0;
}
