//
// Created by Marcel Auer on 04.03.2025.
//

#include "HardGame.h"
#include <cctype> // for std::isalpha
#include <algorithm> // for all_of
#include <unordered_map>


/**
 * @brief Processes the player's word guess and returns the result.
 *
 * This method performs several checks:
 * 1. Verifies that the entered word has exactly 5 letters.
 * 2. Checks if the word contains only letters.
 * 3. Checks if the maximum number of guesses has been reached.
 * 4. Converts the entered word to lowercase.
 * 5. Checks if the entered word is a valid guess.
 * 6. Compares the entered word with the solution and checks:
 *    - If correct letters from the previous round are reused.
 *    - If yellow letters from the previous round are reused.
 * 7. Updates the game state (e.g., number of guesses, win status).
 *
 * @param word The word entered by the player to be checked.
 * @return An array of 5 values representing the status of each letter compared
 *         to the solution:
 *         - 0: Letter does not appear in the solution.
 *         - 1: Letter appears in the solution but in the wrong position.
 *         - 2: Letter is correct and in the correct position.
 *
 * @throws NotAFiveLetterWordException If the entered word does not have exactly 5 letters.
 * @throws WordContainsNonLetterException If the entered word contains non-letter characters.
 * @throws GuessLimitReachedException If the maximum number of guesses has been reached.
 * @throws NotAValidWordException If the entered word is not a valid guess.
 * @throws GreenLetterNotReusedException If correct letters from the previous round are not reused.
 * @throws YellowLetterNotReusedException If yellow letters from the previous round are not reused.
 */
std::array<int, 5> HardGame::enterWord(std::string word) {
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
  //checken, ob die Gelben und Grünen buchstaben verwendet wurden.
  for (int i = 0; i < word.length(); ++i) {
    switch (lastRes[i]) {
      case 0: {
        break;
      }
      case 1: {
        if (word.find(lastGuess[i]) == std::string::npos) {
          throw YellowLetterNotReusedException(lastGuess[i]);
        }
        else {break;}
      }
      case 2: {
        if (lastGuess[i] != word[i]) {
          throw GreenLetterNotReusedException(lastGuess[i]);
        }
        else {break;}
      }
    }
  }


  // guesscounter um eins erhöhen
  m_guesses+= 1;

  std::array<int, 5> result = {0, 0, 0, 0, 0};
  // checking the Word with checker.cpp
  result = m_checker->check(word, m_gameData->getSolutionWord());  // nochmal richtig machen, dass die CHeckerfunktion auch tatsächlich aufgerufen wird
  for (int i = 0; i < 5; ++i) {
    std::cout << result[i] << std::endl;
  }

  // last guess ubdaten
  lastGuess = word;
  // lastresult ubdaten
  lastRes = result;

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
