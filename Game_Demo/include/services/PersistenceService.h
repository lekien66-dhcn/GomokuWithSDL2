#pragma once
#ifndef PERSISTENCE_SERVICE_H
#define PERSISTENCE_SERVICE_H

#include <string>
#include <vector>

#include "core/GameConstants.h"

struct PersistedMove {
    int columnIndex;
    int rowIndex;
    int playerMarker;
};

struct GameSnapshot {
    int gameStateCode;
    int currentPlayerMarker;
    bool hasWinner;
    bool isDrawGame;
    int winningLineStartRow;
    int winningLineStartColumn;
    int winningLineEndRow;
    int winningLineEndColumn;
    std::vector<PersistedMove> moveHistory;
    ll boardCells[kBoardSize][kBoardSize];
};

class PersistenceService {
public:
    static bool SaveGameState(const std::string& filePath, const GameSnapshot& snapshot);
    static bool LoadGameState(const std::string& filePath, GameSnapshot& snapshot, bool& hasAnyMove);
    static bool SaveStats(const std::string& filePath, int playerWinCount, int aiWinCount);
    static bool LoadStats(const std::string& filePath, int& playerWinCount, int& aiWinCount);
};

#endif
