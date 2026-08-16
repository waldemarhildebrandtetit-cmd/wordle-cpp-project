//
// Created by Marcel Auer 24.05.2025.
//

#include "Game.h"
#include <algorithm>


/**
 * @brief Checks if the guess limit has been reached.
 *
 * @return true if the number of guesses is greater than or equal to the limit, false otherwise.
 */
bool Game::guessLimitReached() //von Waldemar (fertig)
{
  if (m_guesses >= m_guessLimit) {
    return true;
  } else {
    return false;
  }
}

/**
 * @brief Returns the number of guesses used.
 *
 * @return The number of guesses used.
 */
int Game::usedGuesses() //von Waldemar (fertig)
{
  return m_guesses;
}

/**
 * @brief Returns the guess limit.
 *
 * @return The maximum number of allowed guesses.
 */
int Game::guessLimit() //von Waldemar (fertig)
{
  return m_guessLimit;
}

/**
 * @brief Checks if the player has won the game.
 *
 * @return true if the player has won, false otherwise.
 */
bool Game::won() //von Waldemar (fertig)
{
  return m_won;
}

GameFactory::GameMode Game::getGameMode() const
{
  return m_gameMode;
}

/**
 * @brief Prints the wrong letters to the console.
 *
 * Displays all letters that were guessed but are not in the solution.
 */
void Game::printWrongLetters() const //von Waldemar (fertig)
{
  std::cout << "Wrong letters: ";
  for (char c : wrong_letters) {
    std::cout << c;
  }
  std::cout << std::endl;
}

/**
 * @brief Adds a wrong letter to the set of wrong letters.
 *
 * @param letter The letter to add.
 */
void Game::addWrongLetter(const char letter) //von Waldemar fertig
{
  wrong_letters.insert(letter);
}

/**
 * @brief Prints the correct solution to the console.
 *
 * Displays the solution word the player was supposed to guess.
 */
void Game::printWordleSolution() const //von Waldemar (fertig)
{
  std::cout << "Wordle solution: " << m_gameData->getSolutionWord() << std::endl;
}

/**
 * @brief Adds an observer to the list of observers.
 *
 * @param observer Pointer to the observer to add.
 */
void Game::addObserver(IGameObserver* observer) //fertig waldemar
{
  m_observers.push_back(observer);
}

/**
 * @brief Removes an observer from the list of observers.
 *
 * @param observer Pointer to the observer to remove.
 */
void Game::removeObserver(IGameObserver* observer) //fertig waldemar
{
  m_observers.erase(std::remove(m_observers.begin(), m_observers.end(), observer), m_observers.end());
}

/**
 * @brief Notifies all observers that the game has finished.
 */
void Game::notifyGameFinished() //waldemar fertig
{
  for (IGameObserver* observer : m_observers) {
    observer->onGameFinished(m_guesses, m_won, m_gameMode);
  }
}

