//
// Created by janni on 10.12.2025
//

#include "GameStatistics.h"

#include "Utils.h"

#include <EasyGame.h>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <optional>

GameStatistics::GameStatistics() {
    // Constructor - no initialization needed
}

void GameStatistics::setTrackingEnabled(bool enabled) { //von Waldemar fertig
  m_trackingEnabled = enabled;
}

bool GameStatistics::isTrackingEnabled() const { //von Waldemar fertig
  return m_trackingEnabled;
}

void GameStatistics::onGameFinished(int attempts, bool won, GameFactory::GameMode mode) { //von Waldemar fertig
  if (isTrackingEnabled()) {
    collectResult(attempts, won, mode);
  }
}

void GameStatistics::collectResult(int attempts, bool won, GameFactory::GameMode mode) { //von Waldemar fertig
  m_results.push_back({attempts, won, mode});
}

std::string GameStatistics::encryptData(const std::string& data, int encryptionKey) { //nur optional
  std::string encrypted = data;
  const auto key = static_cast<unsigned char>(encryptionKey);

  for (char& letter : encrypted) {
    letter = static_cast<char>(static_cast<unsigned char>(letter) ^ key);
  }

  return encrypted;
}

std::string GameStatistics::decryptData(const std::string& data, int encryptionKey) { //nur optional
  return encryptData(data, encryptionKey);
}


bool GameStatistics::saveToFile(const std::string& filename) { //von Waldemar fertig
  std::ofstream file(filename);
  if (!file.is_open()) {
    return false;
  }

  file << "attempts,won,mode\n";
  for (const auto& result : m_results) {
    file << result.attempts << "," << (result.won ? 1 : 0) << "," << static_cast<int>(result.mode) << "\n";
  }

  return static_cast<bool>(file);
}


bool GameStatistics::saveToFile(const std::string& filename, int encryptionKey) { //nur optional
  std::ostringstream plaintext;
  plaintext << "attempts,won,mode\n";

  for (const auto& result : m_results) {
    plaintext << result.attempts << "," << (result.won ? 1 : 0) << "," << static_cast<int>(result.mode) << "\n";
  }

  const std::string encrypted = encryptData(plaintext.str(), encryptionKey);

  std::ofstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    return false;
  }

  file.write(encrypted.data(), static_cast<std::streamsize>(encrypted.size()));
  return static_cast<bool>(file);
}


std::map<std::string, int> GameStatistics::loadFromFile(const std::string& filename) { //von Waldemar fertig
  std::map<std::string, int> statistics;

  std::ifstream file(filename);
  if (!file.is_open()) {
    return statistics;
  }

  std::string line;
  std::vector<GameResult> loadedResults;
  while (std::getline(file, line)) {
    if (line.empty() || line == "attempts,won,mode") {
      continue;
    }

    std::istringstream iss(line);
    int attempts = 0;
    int won = 0;
    int mode = 0;
    char comma1 = '\0';
    char comma2 = '\0';
    char extra = '\0';

    if ((iss >> attempts >> comma1 >> won >> comma2 >> mode) &&
        !(iss >> extra) &&
        comma1 == ',' &&
        comma2 == ',' &&
        attempts >= 0 &&
        (won == 0 || won == 1) &&
        mode >= 0 &&
        mode <= 2) {
      loadedResults.push_back({attempts, won == 1, static_cast<GameFactory::GameMode>(mode)});
    }
  }

  m_results = loadedResults;

  if (!m_results.empty()) {
    statistics["totalGames"] = getTotalGames();
    statistics["wonGames"] = getWonGames();
    statistics["lostGames"] = getLostGames();
    statistics["winRate"] = static_cast<int>(getWinRate());
  }

  return statistics;
}


std::map<std::string, int> GameStatistics::loadFromFile(const std::string& filename, int encryptionKey) { //nur optional
  std::map<std::string, int> statistics;

  std::ifstream file(filename, std::ios::binary);
  if (!file.is_open()) {
    return statistics;
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  const std::string decrypted = decryptData(buffer.str(), encryptionKey);

  std::istringstream content(decrypted);
  std::string line;
  std::vector<GameResult> loadedResults;

  while (std::getline(content, line)) {
    if (line.empty() || line == "attempts,won,mode") {
      continue;
    }

    std::istringstream iss(line);
    int attempts = 0;
    int won = 0;
    int mode = 0;
    char comma1 = '\0';
    char comma2 = '\0';
    char extra = '\0';

    if ((iss >> attempts >> comma1 >> won >> comma2 >> mode) &&
        !(iss >> extra) &&
        comma1 == ',' &&
        comma2 == ',' &&
        attempts >= 0 &&
        (won == 0 || won == 1) &&
        mode >= 0 &&
        mode <= 2) {
      loadedResults.push_back({attempts, won == 1, static_cast<GameFactory::GameMode>(mode)});
    }
  }

  m_results = loadedResults;

  if (!m_results.empty()) {
    statistics["totalGames"] = getTotalGames();
    statistics["wonGames"] = getWonGames();
    statistics["lostGames"] = getLostGames();
    statistics["winRate"] = static_cast<int>(getWinRate());
  }

  return statistics;
}


int GameStatistics::getTotalGames(std::optional<GameFactory::GameMode> mode) const { //von Waldemar fertig
  if (!mode) {
    return static_cast<int>(m_results.size());
  }

  int total = 0;
  for (const auto& result : m_results) {
    if (result.mode == *mode) {
      total++;
    }
  }

  return total;
}



int GameStatistics::getWonGames(std::optional<GameFactory::GameMode> mode) const { //von Waldemar fertig
  int wonCount = 0;
  for (const auto& result : m_results) {
    if (result.won && (!mode || result.mode == *mode))
      wonCount++;
  }
  return wonCount;
}



int GameStatistics::getLostGames(std::optional<GameFactory::GameMode> mode) const { //von Waldemar fertig
  int lostCount = 0;
  for (const auto& result : m_results) {
    if (!result.won && (!mode || result.mode == *mode))
      lostCount++;
  }
  return lostCount;
}



double GameStatistics::getWinRate(std::optional<GameFactory::GameMode> mode) const { //von Waldemar fertig
  int total = getTotalGames(mode);
  if (total == 0) {
    return 0.0;
  }

  int won = getWonGames(mode);

  double rate = (static_cast<double>(won) / static_cast<double>(total)) * 100.0;

  return rate;
}

void GameStatistics::clear() { //von Waldemar fertig
  m_results.clear();
}

void GameStatistics::statisticMenu() { //von Waldemar (das war nervig man)

  bool inMenu = true;

  while (inMenu) {
    std::cout << "\n=== STATISTICS MENU ===" << std::endl;
    std::cout << "1. General Overview" << std::endl;
    std::cout << "2. Easy Mode Statistics" << std::endl;
    std::cout << "3. Normal Mode Statistics" << std::endl;
    std::cout << "4. Hard Mode Statistics" << std::endl;
    std::cout << "5. Clear All Statistics" << std::endl;
    std::cout << "6. Return to Main Menu" << std::endl;
    std::cout << "Enter your choice: ";

    int choice;
    if (!(std::cin >> choice)) {
      // falls Nutzer dummes eingibt
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "Invalid input. Please enter a number." << std::endl;
      continue;
    }

    switch (choice) {
      case 1: {
        // General Overview
        std::cout << "\n--- General Overview ---" << std::endl;
        std::cout << "Total Games: " << getTotalGames(std::nullopt) << std::endl;
        std::cout << "Won Games:   " << getWonGames(std::nullopt) << std::endl;
        std::cout << "Lost Games:  " << getLostGames(std::nullopt) << std::endl;
        std::cout << "Win Rate:    " << getWinRate(std::nullopt) << "%" << std::endl;
        break;
      }
      case 2: {
        // Easy Mode Overview
        auto mode = GameFactory::GameMode::Easy;
        std::cout << "\n--- Easy Mode Overview ---" << std::endl;
        std::cout << "Total Games: " << getTotalGames(mode) << std::endl;
        std::cout << "Won Games:   " << getWonGames(mode) << std::endl;
        std::cout << "Lost Games:  " << getLostGames(mode) << std::endl;
        std::cout << "Win Rate:    " << getWinRate(mode) << "%" << std::endl;
        break;
      }
      case 3: {
        // Normal Mode Overview
        auto mode = GameFactory::GameMode::Normal;
        std::cout << "\n--- Normal Mode Overview ---" << std::endl;
        std::cout << "Total Games: " << getTotalGames(mode) << std::endl;
        std::cout << "Won Games:   " << getWonGames(mode) << std::endl;
        std::cout << "Lost Games:  " << getLostGames(mode) << std::endl;
        std::cout << "Win Rate:    " << getWinRate(mode) << "%" << std::endl;
        break;
      }
      case 4: {
        // Hard Mode Overview
        auto mode = GameFactory::GameMode::Hard;
        std::cout << "\n--- Hard Mode Overview ---" << std::endl;
        std::cout << "Total Games: " << getTotalGames(mode) << std::endl;
        std::cout << "Won Games:   " << getWonGames(mode) << std::endl;
        std::cout << "Lost Games:  " << getLostGames(mode) << std::endl;
        std::cout << "Win Rate:    " << getWinRate(mode) << "%" << std::endl;
        break;
      }
      case 5: {
        // Clearing all statistics
        m_results.clear();
        std::cout << "\nAll statistics have been cleared!" << std::endl;
        break;
      }
      case 6: {
        // Return to main menu
        inMenu = false;
        break;
      }
      default:
        std::cout << "Invalid choice! Please select an option between 1 and 6." << std::endl;
        break;
    }
  }
}
