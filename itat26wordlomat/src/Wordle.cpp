//
// Created by Marcel Auer on 27.02.2025.
//
#include "Wordle.h"
#include <sstream>

/**
 * @brief Constructs a Wordle object and initializes the game data.
 *
 * This constructor loads the solution words, valid guesses, and determines
 * the solution word based on the provided seed.
 *
 * @param seed An integer used to select the solution word.
 */
Wordle::Wordle(const int seed) //von Waldemar korrigiert (fertig)
{
  //Wörter aus Datei lesen
  loadWordsWithEntropy();
  getWordleSolutionWord(seed);
}

/**
 * @brief Loads all words with entropy from words-with-entropy.csv.
 *
 * Reads words from the file `../data/words-with-entropy.csv`.
 * All words are stored in `wordle_valid_guesses`.
 * Words with is_solution=1 are also stored in `wordle_solution_words`.
 */
void Wordle::loadWordsWithEntropy() //von Waldemar geschrieben (fertig)
{
  //Datei öffnen
  std::ifstream file("../data/words-with-entropy.csv");

  //Prüfen obs geklappt hat
  if (!file.is_open()) {
    throw std::runtime_error("Could not open file");
  }
  //String "line" erstellen zum speichern
  std::string line;

  //Zeile für Zeile in "line" speichern
  std::getline(file, line);
  while (std::getline(file, line)) {
    std::istringstream iss(line);

    //Variablen initialisieren
    std::string word;
    std::string is_solution;
    std::string first_entropy;

    //Wörter, Zahlenwert und 0,1 mit Komma trennen
    if (std::getline(iss, word, ',') &&
        std::getline(iss, is_solution, ',') &&
        std::getline(iss, first_entropy, ',')) {

      //Mögliche Guesses abspeichern
      wordle_valid_guesses.insert(word);

      //Mögliche Lösungswörter abspeichern
      if (is_solution == "1")
        wordle_solution_words.insert(word);
        }
  }
}

/**
 * @brief Selects the solution word based on the provided seed.
 *
 * Uses the seed to determine the solution word from the set of solution words.
 * Also identifies letters with multiple occurrences in the solution word.
 *
 * @param seed An integer used to select the solution word.
 */
void Wordle::getWordleSolutionWord(const int seed) //von Waldemar (fertig)
{
  if (wordle_solution_words.empty()) {
    throw std::runtime_error("No solution words loaded");
  }

  const auto size = static_cast<int>(wordle_solution_words.size());
  int index = seed % size;
  if (index < 0) {
    index += size;
  }

  auto it = wordle_solution_words.begin();
  std::advance(it, index);
  solution = *it;

  letters_with_multiple_occurrences.clear();
  identifyRepeatedLetters(solution);
}


/**
 * @brief Identifies letters with multiple occurrences in the solution word.
 *
 * Scans the solution word and adds any letter that appears more than once
 * to the `letters_with_multiple_occurrences` set.
 *
 * @param solution The solution word to analyze.
 */
void Wordle::identifyRepeatedLetters(std::string solution) //von Waldemar (fertig)
{
  for (char letter : solution) {
    if (solution.find(letter) != solution.rfind(letter)) {
      letters_with_multiple_occurrences.insert(letter);
    }
  }
}

// ===== IGameData Implementation =====

/**
 * @brief Returns the current solution word.
 *
 * @return The solution word as std::string
 */
std::string Wordle::getSolutionWord() const //Waldemar fertig
{
  return solution;
}

/**
 * @brief Returns the set of valid guesses.
 *
 * @return Constant reference to the set of all valid Wordle words
 */
const std::unordered_set<std::string>& Wordle::getValidGuesses() const //Waldemar Fertig
{
  return wordle_valid_guesses;
}

/**
 * @brief Returns the letters with multiple occurrences.
 *
 * @return Constant reference to the set of repeated letters
 */
const std::unordered_set<char>& Wordle::getRepeatedLetters() const //Waldemar fertig
{
  return letters_with_multiple_occurrences;
}
