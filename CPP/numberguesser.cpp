#include <iostream>
#include <cstdlib>
#include <ctime>

/* Number guessing game, bank account simulation :D */

//    std::vector<int> numbers = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

int maintwo()
{

	srand(static_cast<unsigned int>(time(0)));

	int numberToGuess = rand() % 100;
	int pickedNumber;

	bool playing = true;

	std::cout << "Welcome to Number Guessing Game!" << "\n";

	while (playing)
	{

		std::cout << "Please pick a number: " << " ";
		std::cin >> pickedNumber;

		if (pickedNumber > numberToGuess)
		{
			std::cout << "The number is smaller, keep guessing!" << "\n";
		}

		else if (pickedNumber < numberToGuess)
		{
			std::cout << "The number is bigger, keep guessing!" << "\n";
		}

		else 
		{
			std::cout << "You guessed correctly\n";
			std::cout << "elooo";
			break;
		}


	}

	return 0;

}
