//
// Created by janni on 25.11.2025.
//

#include "../include/GameManager.h"

#include <Interface.h>

#include "../include/CLI.h"
#include "../include/GameStatistics.h"

#include <exception>

/**
 * @brief Constructor for GameManager.
 *
 * Stores the configuration parameters for later use.
 *
 * @param seed Random seed for Wordle generation
 * @param guessCount Number of allowed guesses
 * @param gameMode Game difficulty mode
 */
GameManager::GameManager(int seed, int guessCount, GameFactory::GameMode gameMode)
        : m_seed(seed), m_guessCount(guessCount), m_gameMode(gameMode), m_statistics(std::make_unique<GameStatistics>()) {}

/**
 * @brief Initializes the game and creates all necessary dependencies.
 *
 * Orchestrates the creation of:
 * - Game instance via GameFactory (which in turn creates Wordle and Checker)
 * - CLI Interface instance
 *
 * @return true if initialization was successful, false otherwise
 */
bool GameManager::initialize() { //von Waldemar fertig
  try {
    auto game = GameFactory::createGame(m_gameMode, m_guessCount, m_seed);
    if (!game) {
      m_game = nullptr;
      m_player.reset();
      return false;
    }

    Game* gamePointer = game.get();
    auto player = std::make_unique<CLI>(std::move(game));

    m_player = std::move(player);
    m_game = gamePointer;
    return true;
  } catch (const std::exception&) {
    m_game = nullptr;
    m_player.reset();
    return false;
  }
}

bool GameManager::newGame(int seed, int guessCount, GameFactory::GameMode gameMode) { //von Waldemar fertig
  m_seed = seed;
  m_guessCount = guessCount;
  m_gameMode = gameMode;

  return initialize();
}

/**
 * @brief Starts the game loop.
 *
 * Delegates to the Interface instance to handle the actual game flow.
 * This method should only be called after initialize() returns true.
 */
void GameManager::startGame() { //von Waldemar fertig
  if ((!m_player || !m_game) && !initialize()) {
    std::cout << "Failed to initialize the game." << std::endl;
    return;
  }

  m_player->start();
  recordGameResult();
}

/**
 * @brief Gets the current game instance.
 *
 * @return Pointer to the Game instance (or nullptr if not initialized)
 */
Game* GameManager::getGame() const { //von Waldemar fertig
  if (!m_game)
    return nullptr;
  return m_game;
}

/**
 * @brief Gets game mode.
 *
 * @return The current game mode
 */
GameFactory::GameMode GameManager::getGameMode() const { //fertig waldemar
  return m_gameMode;
}

/**
 * @brief Gets guess count.
 *
 * @return The number of guesses allowed
 */
int GameManager::getGuessCount() const { //fertig waldemar
  return m_guessCount;
}

/**
 * @brief Gets seed.
 *
 * @return The random seed used
 */
int GameManager::getSeed() const { //fertig waldemar
  return m_seed;
}

GameStatistics* GameManager::getStatistics() const { //fertig waldemar
  return m_statistics.get();
}

void GameManager::recordGameResult() { //fertig von Waldemar
  if (!m_statistics || !m_game) {
    return;
  }

  m_statistics->collectResult(m_game->usedGuesses(), m_game->won(), m_gameMode);
}


bool GameManager::saveStatistics(const std::string& filename) { //von Waldemar fertig
  if (!m_statistics)
    return false;
  return m_statistics->saveToFile(filename);
}


std::map<std::string, int> GameManager::loadStatistics(const std::string& filename) { //von Waldemar fertig
  if (!m_statistics) {
    return {};
  }

  return m_statistics->loadFromFile(filename);
}


void GameManager::startBotGame() { //von Waldemar fertig
  if ((!m_player || !m_game) && !initialize()) {
    std::cout << "Failed to initialize the game." << std::endl;
    return;
  }

  m_player->startBotGame();
  if (m_trackBotStatistics) {
    recordGameResult();
  }
}

void GameManager::setTrackBotStatistics(bool track) { //von waldemar fertig
  m_trackBotStatistics = track;
}

bool GameManager::getTrackBotStatistics() const { //von Waldemar fertig
  return m_trackBotStatistics;
}

