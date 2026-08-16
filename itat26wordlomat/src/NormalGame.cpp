//
// Created by Linus Reuter on 13.06.24.
//

#include "NormalGame.h"
#include <cctype> // for std::isalpha
#include <algorithm> // for all_of
#include <unordered_map>
/**
 * @brief Processes the player's word guess and returns the result.
 *
 * * This method performs several checks:
 * 1. Verifies that the entered word has exactly 5 letters.
 * 2. Checks if the word contains only letters.
 * 3. Checks if the maximum number of guesses has been reached.
 * 4. Converts the entered word to lowercase.
 * 5. Checks if the entered word is a valid guess.
 * 6. Updates the game state (e.g., number of guesses, win status).
 *
 * @param word The player's guessed word.
 * @return An array of integers representing the result of the guess:
 *         - 2: Correct letter in the correct position.
 *         - 1: Correct letter in the wrong position.
 *         - 0: Incorrect letter.
 * @throws NotAFiveLetterWordException If the guessed word does not have exactly
 * 5 letters.
 * @throws GuessLimitReachedException If the player has reached the maximum
 * number of guesses.
 * @throws NotAValidWordException If the guessed word is not in the list of
 * valid guesses.
 * @throws WordContainsNonLetterException If the guessed word contains
 * non-letter characters.
 */
std::array<int, 5> NormalGame::enterWord(std::string word) {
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

  //alles in Kleinbuchstaben umwandeln
  std::transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {
      return std::tolower(c);
  });
  // ================= TYP-CHECK 5: VALID GUESS CHECK =================
  // Wir holen uns die Liste der erlaubten Wörter über den shared_ptr m_gameData
  const auto& validGuesses = m_gameData->getValidGuesses();

  // Wir prüfen, ob das vom Spieler eingegebene Wort in der Liste existiert
  if (validGuesses.find(word) == validGuesses.end()) {
    throw NotAValidWordException(word);
  }
  // guesscounter um eins erhöhen
  m_guesses+= 1;

  std::array<int, 5> result = {0, 0, 0, 0, 0};
  // checking the Word with checker.cpp
  result = m_checker->check(word, m_gameData->getSolutionWord());  // nochmal richtig machen, dass die CHeckerfunktion auch tatsächlich aufgerufen wird
  for (int i = 0; i < 5; ++i) {
    std::cout << result[i] << std::endl;
  }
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
