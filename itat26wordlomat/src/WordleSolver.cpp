//
// Created by janni on 09.02.2026.
//

#include "../include/WordleSolver.h"
#include "../include/GameExceptions.h"
#include "Checker.h"
#include <cmath>
#include <fstream>
#include <algorithm>
#include <iostream>
#include <sstream>

/**
 * @brief Lädt die Wortlisten aus words-with-entropy.csv.
 *
 * Liest alle Wörter mit is_solution=1 und ihre vorberechneten Entropie-Werte.
 */
void WordleSolver::loadWords() {
  std::ifstream file("../data/words-with-entropy.csv");
  /*throw std::logic_error("WordleSolver::loadWords is not implemented yet.");*/
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file");
  }
  else{
    std::string line;


    std::getline(file, line);
    while (std::getline(file, line)) {
      std::istringstream iss(line);


      std::string word;
      std::string is_solution;
      std::string first_entropy;


      if (std::getline(iss, word, ',') && std::getline(iss, is_solution, ',') &&
          std::getline(iss, first_entropy, ',')) {
        allWords.push_back(word);//alle Wörter Speichern
        if (useAllWordsForFirstGuess) {
          allValidWords.push_back(word);
          double a{std::stod(first_entropy)};//entropie in double wandel
          precomputedEntropy.insert({word,a //Wörte und ihre entropie gemeinsam Speichern}
        });
        }
        if (is_solution == "1"){
          possibleWords.push_back(word);//Mögliche Lösungen speichern
          if (useAllWordsForFirstGuess==false) {//änderungen werden alle wörter beim ersten guess verwendet
            allValidWords.push_back(word);
            double a{std::stod(first_entropy)};
            precomputedEntropy.insert({word,a });
          }
        }
      }
        }
      }
    }

    /**
     * @brief Calculates the Shannon entropy for a given guess word based on the
     * current possible solutions. The formula used is: H(X) = -Σ p(x) *
     * log2(p(x)), where p(x) is the probability of each pattern. The
     * probability p(x) is calculated as the count of each pattern divided by
     * the total number of possible words.
     * @param guess The guess word.
     * @param possibleWords The current set of possible solution words.
     * @return The expected entropy value.
     */
double WordleSolver::calculateEntropy(const std::string& guess, const std::vector<std::string>& possibleWords) const {
  /*throw std::logic_error("WordleSolver::calculateEntropy is not implemented yet.");
*/
  if (possibleWords.empty())
    return 0.0;

  Checker checker;


  std::unordered_map<std::string, int> patternCounts;

  for (const auto& solution : possibleWords)
  {
    auto pattern = checker.check(guess, solution);//Muster Möglichkeiten berchnen
    patternCounts[patternToString(pattern)]++;
  }

  const double total = static_cast<double>(possibleWords.size());//anzahl möglicher wörter bestimmen
  double entropy = 0.0;

  for (const auto& entry : patternCounts)
  {
    double p = entry.second / total;//Berchnen Wharscheinlichkeit
    entropy -= p * std::log2(p);//Berchnen Entropie
  }

  return entropy;
}


/**
 * @brief Returns the next guess for the bot.
 */
std::string WordleSolver::nextGuess() {
 /* throw std::logic_error("WordleSolver::nextGuess is not implemented yet.");*/
  if (possibleWords.empty())
    throw NoValidGuessesLeftException();

  if (isFirstGuess)
  {
    isFirstGuess = false;//sonderfall erster rate versuch

      const std::vector<std::string>& candidates =
          useAllWordsForFirstGuess ? allWords : possibleWords;

      double bestEntropy = -1.0;
      std::string bestWord;

      for (const auto& word : candidates)//herausfinden des worte mit der höchsten entropie
      {
        auto it = precomputedEntropy.find(word);

        if (it == precomputedEntropy.end())
          continue;

        if (it->second > bestEntropy)
        {
          bestEntropy = it->second;
          bestWord = word;
        }
      }

      if (bestWord.empty())
        throw NoMaximumEntropyException();

      return bestWord;

  }

  double bestEntropy = -1.0;//alle anderen versuche

  std::string bestWord;
  std::pair<std::string, double> entropyResults = {};
  std::vector<std::pair<std::string, double>> entropyResult;
  for (const auto& word : possibleWords)
  {
    double entropy = calculateEntropy(word, possibleWords);
    entropyResults.first = word;
    entropyResults.second = entropy;
    entropyResult.push_back(entropyResults);
    if (entropy > bestEntropy)//herausfinden des worte mit der höchsten entropie
    {
      bestEntropy = entropy;
      bestWord = word;
    }
  }
  printEntropyResults(entropyResult);
  if (bestWord.empty())
    throw NoMaximumEntropyException();



  return bestWord;

}

/**
 * @brief Adds letters to the absentLetters set based on the guess and feedback.
 *        Letters are added only if they are marked as Absent and not present elsewhere as Correct or Present.
 * @param guess The guessed word.
 * @param feedback The feedback vector for the guess.
 */
void WordleSolver::addAbsentLetters(const std::string& guess, const std::array<int, 5>& feedback) {
  /*throw std::logic_error("WordleSolver::addAbsentLetters is not implemented yet.");*/
  for (int i = 0; i < 5; ++i)
  {

    if (feedback[i] != 0)// Ignoriern von Grün und Gelben Buchstaben
      continue;

    bool appearsElsewhere = false;//Auf dublikate überprüfen


    for (int j = 0; j < 5; ++j)
    {
      if (i == j)
        continue;

      if (guess[i] == guess[j] && feedback[j] != 0)
      {
        appearsElsewhere = true;
        break;
      }
    }

    if (!appearsElsewhere)
      absentLetters.insert(guess[i]);//entscheidet ob der buchstabe nicht im Wort vorkommt
  }
}



/**
 * @brief Updates the list of possible words based on feedback.
 *
 * @param guess The word that was guessed
 * @param feedback Array where:
 *   - 0 = letter not in word (grey)
 *   - 1 = letter in word but wrong position (yellow)
 *   - 2 = letter in correct position (green)
 */
void WordleSolver::updatePossibleWords(const std::string& guess, const std::array<int, 5>& feedback) {
  /*throw std::logic_error("WordleSolver::updatePossibleWords is not implemented yet.");*/
  Checker checker;

  addAbsentLetters(guess, feedback);

  std::vector<std::string> remaining;

  for (const auto& word : possibleWords)
  {
    if (checker.check(guess, word) == feedback)
    {
      remaining.push_back(word);
    }
  }

  possibleWords = std::move(remaining);//Wörter die nicht mehr in frage kommen aus der listet entnehmen(Liste überschreiben)
  allValidWords = allValidWords;
}

/**
 * @brief Prints information about the current guessing state.
 *        Displays the number of possible solutions remaining.
 */
void WordleSolver::printGuessingInfo() const {
  /*throw std::logic_error("WordleSolver::printGuessingInfo is not implemented yet.");*/
  std::cout << "\nUebrige Loesungen: "//ausgabe der anzahl der möglichen Lösungen
              << possibleWords.size()
              << std::endl;
}

/**
 * @brief Prints the entropy results for the remaining possible words.
 * @param entropyResults A vector of pairs containing words and their corresponding entropy values.
 */
void WordleSolver::printEntropyResults(const std::vector<std::pair<std::string, double>>& entropyResults) {
  /* throw std::logic_error("WordleSolver::printEntropyResults is not implemented yet.");*/
  std::cout << "\nEntropie ergbnisse:\n";//ausgabe der Entropie werte für jede mögliche Lösung

  for (const auto& entry : entropyResults)
  {
    std::cout << entry.first//ausgabe wort
              << " : "
              << entry.second//ausgabe Entropie
              << '\n';
  }
}


  /**
   * @brief Prints the best guess word based on maximum entropy.
   * @param guess The best guess word.
   */
  void WordleSolver::printBestGuess(const std::string& guess) {
  /*throw std::logic_error("WordleSolver::printBestGuess is not implemented yet.");*/
  std::cout << "\nBestes Wort: " << guess << std::endl;//Das geratene Wort ausgebn
}





  std::string WordleSolver::patternToString(const std::array<int, 5>& pattern) {
    /* throw std::logic_error("WordleSolver::patternToString is not implemented yet.");*/
    std::string result;
    result.reserve(5);

    for (int value : pattern)
      result += static_cast<char>('0' + value);

    return result;
  }

