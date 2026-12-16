  struct GameState 
  {
    std::string word;
    const int maxTries = 6;
    int tries = 0;
    bool won = false;

    std::unordered_set<unsigned char> guessedLetters{};
    std::vector<unsigned char> wordProgress{};
    std::vector<unsigned char> chancesLeft{};

    GameState(const std::string& gameWord) : word(gameWord) {
      wordProgress.resize(word.size(), '_');
      chancesLeft.resize(maxTries, '+');
    }

  };

  void DisplayHUD( const std::vector<unsigned char>& lines,
                   const std::vector<unsigned char>& chances )
  {
    std::cout << "The word: ";
    for ( const auto& c : lines )
    {
      std::cout << c;
    }
    std::cout << "  Wrong guesses: ";
    for ( const auto& c : chances )
    {
      std::cout << c;
    }
    std::cout << '\n';
  }

}

std::string getInput()
{
  bool validInput = false;
  while ( !validInput )
  std::cout << "Enter your next letter (a-z): ";
  std::string input{};
  std::getline( std::cin, input );
  return input;
}

int processArgs( char* argv[] )
{
  try {
    int value = std::stoi(argv[1]);
    if ( value < 0 || value >= static_cast<int>(Hangman::WordList::WORDS.size()) )
    {
      std::cerr << "Given value out of bounds!\n";
      return -1;
    }
    return value;
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "Invalid argument!\n";
    return -1;
  }
  catch (const std::out_of_range&) {
    std::cerr << "Number out of range!\n";
    return -1;
  }
}

int main( [[maybe_unused]] int argc, [[maybe_unused]] char *argv[] )
{
  if ( argc > 2 )
  {
    std::cerr << "Too many args!\n";
    return 1;
  }
  std::size_t pick{}; // defaults to 0
  if ( argc == 2 )
  {
    int result = processArgs(argv);
    if ( result == -1 )
    {
      std::cerr << "Something went wrong...\n";
      return 1;
    }
    pick = static_cast<std::size_t>(result); 
  }

  std::cout // Intro
    << "Welcome to C++man (a variant of Hangman)\n"
    << "To win: guess the word. To lose: run out of pluses.\n\n";

  Hangman::GameState game(Hangman::WordList::WORDS[pick]);
  while ( game.tries < game.maxTries )
  {
    Hangman::DisplayHUD( game.wordProgress, game.chancesLeft );

    std::string input = getInput();
    if ( input.size() != 1 || !std::isalpha(static_cast<unsigned char>(input.front())) )
    {
      std::cout << "That wasn't a valid input.  Try again.\n\n";
    } else {
      unsigned char letter = std::tolower(static_cast<unsigned char>(input.front()));

      bool alreadyPicked = std::find(game.guessedLetters.begin(), game.guessedLetters.end(), letter)
                           != game.guessedLetters.end();

      if ( !alreadyPicked )
      {
        game.guessedLetters.insert(letter);
        auto it = std::find(game.word.begin(), game.word.end(), letter);
        if ( it != game.word.end() )
        {
          std::cout << "Yes, '" << letter << "' is in the word!\n\n";
        } else {
          std::cout << "letter not foun!";
        }
                  

      }
    }
    return 1;
  }

  return 0;
}