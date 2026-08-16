//
// Created by Marcel Auer on 04.03.2025.
//

#include "CLI.h"
#include <iostream>

#include "Utils.h"
#include <EasyGame.h>
#include <GameFactory.h>
#include <HardGame.h>
#include <NormalGame.h>
#include <vector>
#include "WordleSolver.h"

namespace { //von Waldemar (ergänzt)
const char* gameModeToString(GameFactory::GameMode mode) {
  switch (mode) {
    case GameFactory::GameMode::Easy:
      return "Easy";
    case GameFactory::GameMode::Normal:
      return "Normal";
    case GameFactory::GameMode::Hard:
      return "Hard";
  }
  return "Unknown";
}
}

/**
 * @brief Constructs a CLI interface for the game.
 *
 * Initializes the CLI with a unique pointer to a Game instance.
 *
 * @param game A unique pointer to the Game instance to be used.
 */
CLI::CLI(std::unique_ptr<Game> game) : Interface(std::move(game)) {}

/**
 * @brief Starts the game loop for the CLI interface.
 *
 * Handles user input, validates guesses, and updates the game state.
 * Displays appropriate messages for invalid input, game progress, and
 * the final result (win or lose).
 */
void CLI::start() { //von Waldemar fertig
  printGameHeader();

  while (!game->won() && !game->guessLimitReached()) {
    std::cout << "Enter your guess: ";
    std::string guess;
    std::cin >> guess;

    std::array<int, 5> result = game->enterWord(guess);

    m_guesses.push_back(guess);
    m_results.push_back(result);
    printState();
  }
  if (game->won()) {
    std::cout << "Congratulations! You won!" << std::endl;
  }
  else {
    std::cout << "Sorry, you lost." << std::endl;
    game->printWordleSolution();
  }
}

/**
 * @brief Prints the game header to the console.
 *
 * Clears the screen and displays general game information, including
 * the game mode and the number of guesses left.
 */
void CLI::printGameHeader() const { //von Waldemar fertig
  std::cout << "========================================\n";
  std::cout << "                 Wordle                 \n";
  std::cout << "========================================\n";

  std::cout << "Game mode: " << gameModeToString(game->getGameMode()) << "\n";
  // Benutzte Guesses abgezogen vom gesamten Limit
  std::cout << "Guesses left: " << game->guessLimit() - game->usedGuesses() << "\n";
}

/**
 * @brief Starts the bot game loop where the WordleSolver plays.
 *
 * The bot automatically generates guesses using the WordleSolver,
 * processes the feedback, and updates its word list until the game ends.
 */
void CLI::startBotGame() {

  /*throw std::logic_error("CLI::startBotGame is not implemented yet.");*/
  printGameHeader();

  WordleSolver solver;
  solver.loadWords();

  while (!game->won() && !game->guessLimitReached())//Schleife geht bis das Spiel endet
  {
    std::string guess = solver.nextGuess();



    std::array<int,5> result = game->enterWord(guess);//auslesen der möglichkeiten

    solver.updatePossibleWords(guess, result);//Rückgabe der ergebnisse
    solver.printGuessingInfo();
    solver.printBestGuess(guess);

    m_guesses.push_back(guess);

    m_results.push_back(result);


  }
//Hat der bot gewonnen?
  if (game->won())
  {
    std::cout << " Der Bot hat das Wordle geloest." << std::endl;
  }
  else
  {
    std::cout << "Der Bot hat das Wordle nicht geloest." << std::endl;

  }
}
