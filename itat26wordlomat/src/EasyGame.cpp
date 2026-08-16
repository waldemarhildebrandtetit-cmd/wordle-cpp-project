//
// Created by Linus Reuter on 13.06.24.
//

#include "EasyGame.h"
#include <cctype> // for std::isalpha
#include <algorithm> // for all_of
#include <unordered_map>

/**
 * @brief Processes the entered word and returns the result.
 *
 * This method performs the following steps:
 * 1. Validates that the entered word has exactly 5 letters.#
 * 2. Checks if the word contains only letters.#
 * 3. Ensures the player has not exceeded the maximum number of guesses.
 * 4. Compares the entered word with the solution using the Checker instance.
 * 5. Updates the set of wrong letters for letters not in the solution,
 *    considering letters with multiple occurrences.
 * 6. Increments the guess counter.
 * 7. Checks if the player has won by verifying if all letters are correct.
 *
 * @param word The word entered by the player to be checked.
 * @return An array of 5 integers representing the evaluation of each letter:
 *         - 0: Letter is not in the solution.
 *         - 1: Letter is in the solution but in the wrong position.
 *         - 2: Letter is correct and in the correct position.
 *
 * @throws NotAFiveLetterWordException If the entered word does not have exactly 5 letters.
 * @throws WordContainsNonLetterException If the word contains non-letter characters.
 * @throws GuessLimitReachedException If the player has reached the maximum number of guesses.
 */

std::array<int, 5> EasyGame::enterWord(std::string word) {
  //1.
  if (word.length() != 5) {
    throw NotAFiveLetterWordException(word);
  }
  //2.
  bool onlyletters = std::all_of(word.begin(), word.end(), [](unsigned char c) {
    return std::isalpha(c);
  });

    if (!onlyletters) {
    throw WordContainsNonLetterException(word);
  }
  // 3.Guesslimit checken
  if (Game::guessLimitReached()) {
    throw GuessLimitReachedException();
  }
  // guesscounter um eins erhöhen
  m_guesses+= 1;

  //alles in Kleinbuchstaben umwandeln
  std::transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {
      return std::tolower(c);
  });

  std::array<int, 5> result = {0, 0, 0, 0, 0};

  // checking the Word with checker.cpp
  result = m_checker->check(word, m_gameData->getSolutionWord());  // nochmal richtig machen, dass die CHeckerfunktion auch tatsächlich aufgerufen wird

  //checking if Player has won
  std::array<int, 5> Korrekt = {2,2,2,2,2};
  if (result == Korrekt) {
    m_won = true;
  }

  // falsche buchstaben hinzufügen
  //auf wörter mit meheren gleichen buchstaben prüfen
  std::unordered_map<char, std::vector<int>> charPositions;
  for (int i = 0; i < word.length(); ++i) {
    char c = word[i];
    charPositions[c].push_back(i);
  }

  // Die Map durchgehen und nur die Zeichen ausgeben, die mehr als einmal vorkommen
  for (const auto& pair : charPositions) {
    char falschbuchstabe = pair.first;
    const std::vector<int>& positionen = pair.second;
    //checken ob einer der mehrfachen buchstaben kein falscher buchstabe ist
    int hilf=0;
    for (int i = 0; i < positionen.size(); ++i) {
      if(result[positionen[i]] == 0){
        hilf ++;
      }
    }
    if (hilf == positionen.size()) {
      addWrongLetter(falschbuchstabe);
    }
  }

  return result;
}