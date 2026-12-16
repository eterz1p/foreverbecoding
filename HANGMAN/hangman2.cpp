#include<iostream>
#include<unordered_set>
#include<array>
#include<string_view>
#include<string>
#include<algorithm>

namespace Settings {
  inline constexpr int maxTries = { 6 };
}

namespace WordList {
  inline constexpr std::array<std::string_view, 9> Words 
  { "bibibubu", "komputer", "programming", "laptop",
    "yerba", "polska", "china", "russia", "effective" };
}

namespace Hangman {
  struct State {

    std::string_view word{};
    std::string wordProgress{};
    std::string chancesLeft{};
    std::unordered_set<unsigned char> guessedLetters{};
    int tries{};
    bool won{};

    State(const std::string_view& gameWord) : word(gameWord) {
      wordProgress.resize(word.size(), '_');
      chancesLeft.resize(Settings::maxTries, '+');
    }

  };

  void draw( State& state )
  {
    std::cout << "The word: ";
    for ( const auto& c : state.wordProgress )
    {
      std::cout << c;
    }
    std::cout << "  Wrong guesses: ";
    for ( const auto& c : state.chancesLeft)
    {
      std::cout << c;
    }
    std::cout << '\n';
  }

  unsigned char getInput()
  {
    while ( true ) 
    {
      std::cout << "Enter your next letter (a-z): ";
      std::string input{};
      std::getline( std::cin, input );
      if ( input.size() != 1 || !std::isalpha(static_cast<unsigned char>(input.front())) )
      {
        std::cout << "That wasn't a valid input.  Try again.\n\n";
        continue;
      } else {
        unsigned char letter = std::tolower(static_cast<unsigned char>(input.front()));
        return letter;
      }
    }
  }

  void updateWordProgress( State& state, unsigned char c )
  {
    for ( std::size_t idx = 0; idx < std::size(state.word); ++idx )
    {
      if ( c == state.word[idx] ) { state.wordProgress[idx] = c; }
    }
  }

  void updateChancesLeft( State& state, unsigned char c )
  {
    state.chancesLeft[(Settings::maxTries - 1) - state.tries] = c;
  }

  bool GameOver( State& state )
  {
    return !(std::find( state.wordProgress.begin(), state.wordProgress.end(), '_') 
             != state.wordProgress.end());
  }


  void processGuess( State& state, unsigned char c )
  {
    bool alreadyPicked = std::find(state.guessedLetters.begin(), state.guessedLetters.end(), c)
                         != state.guessedLetters.end();
    if ( alreadyPicked )
    {
      std::cout << "You already guessed that.  Try again.\n\n";
      return;
    }
    state.guessedLetters.insert(c);
    auto it = std::find( state.word.begin(), state.word.end(), c );
    if ( it != state.word.end() )
    {
      std::cout << "Yes, '" << c << "' is in the word!\n\n";
      updateWordProgress( state, c );
    } else {
      std::cout << "No, '" << c << "' is not in the word!\n\n";
      updateChancesLeft( state, c );
      state.tries++;
    }
    if ( GameOver( state ) ) 
    {
      state.won = true;
    }
  }

}

int processArgs( char* argv[], const std::array<std::string_view, 9>& words )
{
  try {
    int value = std::stoi(argv[1]);
    if ( value < 0 || value >= static_cast<int>(std::size(words)) )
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
    int result = processArgs( argv, WordList::Words );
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

  Hangman::State state(WordList::Words[pick]);
  while ( state.tries < Settings::maxTries && !state.won )
  {
    Hangman::draw( state );
    unsigned char c = Hangman::getInput();
    Hangman::processGuess( state, c );
  }

  if ( state.won )
  {
    std::cout << "You won!  The word was: " << state.word << std::endl;
  } else {
    std::cout << "You lost!  The word was: " << state.word << std::endl;  
  }

  return 0;
  
}
