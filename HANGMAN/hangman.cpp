#include<iostream>
#include<utility>
#include<cctype>
#include<vector>

std::string getInput()
{
  std::cout << "Enter your next letter: ";
  std::string input{};
  std::getline( std::cin, input );
  return input;
}

namespace Hangman {
  namespace WordList {
    std::vector<std::string> WORDS { "bibibubu", "komputer" };
  }
  struct GameState 
  {

  };
}

int main( [[maybe_unused]] int argc, [[maybe_unused]] char *argv[])
{
  if ( argc > 2 )
  {
    std::cerr << "too many args!\n";
    return 1;
  }

  std::size_t pick = 0; // default pick
  if ( argc == 2) 
  {
    try {
      int value = std::stoi(argv[1]);
      if ( value < 0 || value >= static_cast<int>(Hangman::WordList::WORDS.size()) )
         { std::cerr << "given value out of bounds!\n"; return 1; }
      pick = static_cast<std::size_t>(value);
    }
    catch (const std::invalid_argument& e) {
      std::cerr << "Invalid argument!\n";
      return 1;
    }
    catch (const std::out_of_range&) {
      std::cerr << "number out of range!\n";
      return 1;
    }
  }

  std::string wordToGuess = Hangman::WordList::WORDS[pick];
  constexpr int numberOfTries = 6;
  bool hasWon = false;
  int tries = 0;
  unsigned char empty = '_';
  unsigned char chance = '+';

  std::vector<unsigned char> pickedLetters{};
  std::vector<unsigned char> visualWord(wordToGuess.size(), empty);
  std::vector<unsigned char> visualChances(static_cast<std::size_t>(numberOfTries), chance);

  std::cout // Intro
        << "Welcome to C++man (a variant of Hangman)\n"
        << "To win: guess the word. To lose: run out of pluses.\n\n";

  while ( tries < numberOfTries )
  {
    std::cout << "The word: ";
    for ( const auto& c : visualWord )
    {
      std::cout << c;
    }
    std::cout << "  Wrong guesses: ";
    for ( const auto& c : visualChances )
    {
      std::cout << c;
    }
    std::cout << '\n';

    std::string input = getInput();
    if ( input.size() != 1 || !std::isalpha(static_cast<unsigned char>(input.front())) )
    {
      std::cout << "That wasn't a valid input.  Try again.\n\n";
    } else {
      unsigned char letter = std::tolower(static_cast<unsigned char>(input.front()));

      bool letterAlreadyPicked = false;
      for ( const auto& w : pickedLetters )
      {
        if ( letter == w )
        {
          letterAlreadyPicked = true;
        }
      }

      if ( !letterAlreadyPicked )
      {
        pickedLetters.push_back(letter);
        bool matchFound = false;
        for ( std::size_t idx = 0; idx < wordToGuess.size(); ++idx )
        {
          if ( letter == wordToGuess[idx] )
          {
            visualWord[idx] = letter;
            matchFound = true;
          }
        }

        if ( matchFound ) {
          std::cout << "Yes, '" << letter << "' is in the word!\n\n";

          bool lettersLeft = false;
          for ( const auto& c : visualWord )
          {
            if ( c == empty ) 
            {
              lettersLeft = true;
            }
          }
          if ( !lettersLeft )
          {
            hasWon = true;
            break;
          }

        } else {
          visualChances[(numberOfTries - 1) - tries] = letter;
          tries++;
          std::cout << "No, '" << letter << "' is not in the word!\n\n";
        }
      } else {
        std::cout << "You already guessed that.  Try again.\n\n";
      }
      
    }

  }
  if ( hasWon )
  {
    std::cout << "You won!  The word was: " << wordToGuess << std::endl;
  } else {
    std::cout << "You lost!  The word was: " << wordToGuess << std::endl;  
  }
  return 0;
}
