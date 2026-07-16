/*
====================================================================
Project: Candy Crush Game (Console-Based)
Course: Programming Fundamentals (CL-1002)
Description: A simple implementation of Candy Crush with basic
match-3 mechanics, gravity effect, and score tracking
====================================================================
*/

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>
#include <string>
using namespace std;

// Global constants
const int EASY_SIZE = 8;
const int HARD_SIZE = 10;
const int EASY_CANDIES = 5;
const int HARD_CANDIES = 7;

// Function prototypes
void showMenu();
void playGame(int size, int candyTypes, int timeLimit);
void initBoard(char board[][10], int size, int candyTypes);
void displayBoard(char board[][10], int size, int score, int timeLeft);
bool hasMatch(char board[][10], int size);
void swapCandies(char board[][10], int r1, int c1, int r2, int c2);
bool checkMatches(char board[][10], int size, int &score);
void applyGravity(char board[][10], int size);
void fillEmpty(char board[][10], int size, int candyTypes);
char getRandomCandy(int candyTypes);
void saveScore(string name, int score);
void showHighScores();
void setColor(int color);
void saveGame(char board[][10], int size, int score, int timeLeft, int candyTypes);
bool loadGame(char board[][10], int &size, int &score, int &timeLeft, int &candyTypes);

int main()
{
	srand(time(0));
	int choice;

	while (true)
	{
		system("cls");
		showMenu();
		cin >> choice;

		if (choice == 1)
		{
			playGame(EASY_SIZE, EASY_CANDIES, 60);
		}
		else if (choice == 2)
		{
			playGame(HARD_SIZE, HARD_CANDIES, 40);
		}
		else if (choice == 3)
		{
			showHighScores();
		}
		else if (choice == 4)
		{
			// Load saved game
			char board[10][10];
			int size, score, timeLeft, candyTypes;
			if (loadGame(board, size, score, timeLeft, candyTypes))
			{
				cout << "\nGame loaded successfully! Press any key to continue...";
				_getch();
				playGame(size, candyTypes, timeLeft);
			}
			else
			{
				cout << "\nNo saved game found! Press any key...";
				_getch();
			}
		}
		else if (choice == 5)
		{
			cout << "\nThanks for playing!\n";
			break;
		}
	}
	system("pause");
	return 0;
}

// Display main menu
void showMenu()
{
	setColor(14);
	cout << "\n========================================\n";
	cout << "        CANDY CRUSH GAME\n";
	cout << "========================================\n";
	setColor(7);
	cout << "1. Easy Mode (8x8, 60 seconds)\n";
	cout << "2. Hard Mode (10x10, 40 seconds)\n";
	cout << "3. View High Scores\n";
	cout << "4. Load Saved Game\n";
	cout << "5. Exit\n";
	cout << "\nEnter choice: ";
}

// Main game loop
void playGame(int size, int candyTypes, int timeLimit)
{
	char board[10][10];
	int score = 0;
	int timeLeft = timeLimit;
	time_t startTime = time(0);

	initBoard(board, size, candyTypes);

	while (timeLeft > 0)
	{
		system("cls");
		displayBoard(board, size, score, timeLeft);

		// Check for keyboard input
		if (_kbhit())
		{
			char key = _getch();

			// Press P to pause and save
			if (key == 'p' || key == 'P')
			{
				saveGame(board, size, score, timeLeft, candyTypes);
				cout << "\nGame saved! Press any key to continue...";
				_getch();
				return;
			}

			// Get row and column from user
			int r, c;
			cout << "\nEnter row (0-" << size - 1 << "): ";
			cin >> r;
			cout << "Enter column (0-" << size - 1 << "): ";
			cin >> c;

			// Validate input
			if (r < 0 || r >= size || c < 0 || c >= size)
			{
				cout << "Invalid position!";
				Sleep(1000);
				continue;
			}

			cout << "Use arrow keys to swap (Up/Down/Left/Right): ";
			char dir = _getch();

			int newR = r, newC = c;

			// Determine new position based on arrow key
			if (dir == 72) // Up arrow
				newR = r - 1;
			else if (dir == 80) // Down arrow
				newR = r + 1;
			else if (dir == 75) // Left arrow
				newC = c - 1;
			else if (dir == 77) // Right arrow
				newC = c + 1;

			// Check if new position is valid
			if (newR >= 0 && newR < size && newC >= 0 && newC < size)
			{
				// Swap candies
				swapCandies(board, r, c, newR, newC);

				// Check for matches
				if (checkMatches(board, size, score))
				{
					// Keep checking for cascade matches
					while (true)
					{
						applyGravity(board, size);
						fillEmpty(board, size, candyTypes);
						Sleep(500);
						system("cls");
						displayBoard(board, size, score, timeLeft);

						if (!checkMatches(board, size, score))
							break;
					}
				}
				else
				{
					// No match, swap back
					swapCandies(board, r, c, newR, newC);
				}
			}
		}

		// Update time
		timeLeft = timeLimit - (time(0) - startTime);
		Sleep(100);
	}

	// Game over
	system("cls");
	setColor(12);
	cout << "\n========================================\n";
	cout << "           GAME OVER!\n";
	cout << "========================================\n";
	setColor(7);
	cout << "Final Score: " << score << endl;

	string name;
	cout << "\nEnter your name: ";
	cin >> name;
	saveScore(name, score);

	cout << "\nPress any key to continue...";
	_getch();
}

// Initialize board with random candies (no initial matches)
void initBoard(char board[][10], int size, int candyTypes)
{
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			board[i][j] = getRandomCandy(candyTypes);
		}
	}

	// Keep generating until no matches exist
	while (hasMatch(board, size))
	{
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				board[i][j] = getRandomCandy(candyTypes);
			}
		}
	}
}

// Display game board with score and time
void displayBoard(char board[][10], int size, int score, int timeLeft)
{
	setColor(11);
	cout << "Score: " << score << "  |  Time: " << timeLeft / 60 << ":"
		<< (timeLeft % 60 < 10 ? "0" : "") << timeLeft % 60 << endl;
	setColor(7);

	cout << "\n   ";
	for (int j = 0; j < size; j++)
		cout << j << " ";
	cout << endl;

	for (int i = 0; i < size; i++)
	{
		cout << i << "  ";
		for (int j = 0; j < size; j++)
		{
			// Different colors for different candies
			if (board[i][j] == '@') setColor(12);
			else if (board[i][j] == '#') setColor(10);
			else if (board[i][j] == '&') setColor(14);
			else if (board[i][j] == '$') setColor(13);
			else if (board[i][j] == '%') setColor(9);
			else if (board[i][j] == '!') setColor(11);
			else if (board[i][j] == '*') setColor(15);

			cout << board[i][j] << " ";
			setColor(7);
		}
		cout << endl;
	}

	cout << "\nPress 'P' to pause and save game\n";
}

// Check if board has any 3-in-a-row matches
bool hasMatch(char board[][10], int size)
{
	// Check horizontal
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size - 2; j++)
		{
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2])
				return true;
		}
	}

	// Check vertical
	for (int i = 0; i < size - 2; i++)
	{
		for (int j = 0; j < size; j++)
		{
			if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j])
				return true;
		}
	}

	return false;
}

// Swap two candies
void swapCandies(char board[][10], int r1, int c1, int r2, int c2)
{
	char temp = board[r1][c1];
	board[r1][c1] = board[r2][c2];
	board[r2][c2] = temp;
}

// Check and remove matches, update score
bool checkMatches(char board[][10], int size, int &score)
{
	bool found = false;
	bool marked[10][10] = { false };

	// Check horizontal matches
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size - 2; j++)
		{
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2])
			{
				int count = 3;
				marked[i][j] = marked[i][j + 1] = marked[i][j + 2] = true;

				// Check for more than 3
				int k = j + 3;
				while (k < size && board[i][k] == board[i][j])
				{
					marked[i][k] = true;
					count++;
					k++;
				}

				found = true;
				if (count == 3) score += 10;
				else if (count == 4) score += 15;
				else if (count >= 5) score += 20;
			}
		}
	}

	// Check vertical matches
	for (int i = 0; i < size - 2; i++)
	{
		for (int j = 0; j < size; j++)
		{
			if (board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j])
			{
				int count = 3;
				marked[i][j] = marked[i + 1][j] = marked[i + 2][j] = true;

				// Check for more than 3
				int k = i + 3;
				while (k < size && board[k][j] == board[i][j])
				{
					marked[k][j] = true;
					count++;
					k++;
				}

				found = true;
				if (count == 3) score += 10;
				else if (count == 4) score += 15;
				else if (count >= 5) score += 20;
			}
		}
	}

	// Check L-shape patterns
	for (int i = 0; i < size - 2; i++)
	{
		for (int j = 0; j < size - 2; j++)
		{
			// L-shape: horizontal 3 + vertical 3 sharing corner
			if (board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] &&
				board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j])
			{
				marked[i][j] = marked[i][j + 1] = marked[i][j + 2] = true;
				marked[i + 1][j] = marked[i + 2][j] = true;
				score += 25;
				found = true;
			}
		}
	}

	// Remove marked candies
	if (found)
	{
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				if (marked[i][j])
					board[i][j] = ' ';
			}
		}
	}

	return found;
}

// Apply gravity - move candies down
void applyGravity(char board[][10], int size)
{
	for (int j = 0; j < size; j++)
	{
		for (int i = size - 1; i >= 0; i--)
		{
			if (board[i][j] == ' ')
			{
				// Find candy above
				for (int k = i - 1; k >= 0; k--)
				{
					if (board[k][j] != ' ')
					{
						board[i][j] = board[k][j];
						board[k][j] = ' ';
						break;
					}
				}
			}
		}
	}
}

// Fill empty spaces with new candies
void fillEmpty(char board[][10], int size, int candyTypes)
{
	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size; j++)
		{
			if (board[i][j] == ' ')
				board[i][j] = getRandomCandy(candyTypes);
		}
	}
}

// Get random candy character
char getRandomCandy(int candyTypes)
{
	char candies[7] = { '@', '#', '&', '$', '%', '!', '*' };
	return candies[rand() % candyTypes];
}

// Save score to file
void saveScore(string name, int score)
{
	ofstream file("highestScore.txt", ios::app);
	if (file.is_open())
	{
		file << name << " " << score << endl;
		file.close();
	}
}

// Show top 10 high scores
void showHighScores()
{
	system("cls");
	setColor(14);
	cout << "\n========================================\n";
	cout << "        TOP 10 HIGH SCORES\n";
	cout << "========================================\n";
	setColor(7);

	ifstream file("highestScore.txt");
	if (file.is_open())
	{
		string names[100];
		int scores[100];
		int count = 0;

		// Read all scores
		while (file >> names[count] >> scores[count])
		{
			count++;
		}
		file.close();

		// Simple bubble sort
		for (int i = 0; i < count - 1; i++)
		{
			for (int j = 0; j < count - i - 1; j++)
			{
				if (scores[j] < scores[j + 1])
				{
					// Swap scores
					int tempScore = scores[j];
					scores[j] = scores[j + 1];
					scores[j + 1] = tempScore;

					// Swap names
					string tempName = names[j];
					names[j] = names[j + 1];
					names[j + 1] = tempName;
				}
			}
		}

		// Display top 10
		int limit = (count < 10) ? count : 10;
		for (int i = 0; i < limit; i++)
		{
			cout << i + 1 << ". " << names[i] << " - " << scores[i] << endl;
		}
	}
	else
	{
		cout << "No high scores yet!\n";
	}

	cout << "\nPress any key to return...";
	_getch();
}

// Set console text color
void setColor(int color)
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(h, color);
}

// Save current game state
void saveGame(char board[][10], int size, int score, int timeLeft, int candyTypes)
{
	ofstream file("savedGame.txt");
	if (file.is_open())
	{
		file << size << " " << candyTypes << " " << score << " " << timeLeft << endl;
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				file << board[i][j] << " ";
			}
			file << endl;
		}
		file.close();
	}
}

// Load saved game state
bool loadGame(char board[][10], int &size, int &score, int &timeLeft, int &candyTypes)
{
	ifstream file("savedGame.txt");
	if (file.is_open())
	{
		file >> size >> candyTypes >> score >> timeLeft;
		for (int i = 0; i < size; i++)
		{
			for (int j = 0; j < size; j++)
			{
				file >> board[i][j];
			}
		}
		file.close();
		return true;
	}
	return false;
}