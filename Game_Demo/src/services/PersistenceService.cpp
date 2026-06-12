#include "services/PersistenceService.h"

#include <fstream>
#include <sstream>

bool PersistenceService::SaveGameState(const std::string& filePath, const GameSnapshot& snapshot) {
    std::ofstream outputFile(filePath);
    if (!outputFile) {
        return false;
    }

    outputFile << snapshot.gameStateCode << " " << snapshot.currentPlayerMarker << " " << snapshot.hasWinner << " " << snapshot.isDrawGame << " ";
    outputFile << snapshot.winningLineStartRow << " " << snapshot.winningLineStartColumn << " " << snapshot.winningLineEndRow << " " << snapshot.winningLineEndColumn << " ";
    outputFile << snapshot.moveHistory.size() << "\n";

    for (int rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
        for (int columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
            outputFile << snapshot.boardCells[rowIndex][columnIndex] << " ";
        }
        outputFile << "\n";
    }

    for (const auto& moveRecord : snapshot.moveHistory) {
        outputFile << moveRecord.columnIndex << " " << moveRecord.rowIndex << " " << moveRecord.playerMarker << "\n";
    }

    return true;
}

bool PersistenceService::LoadGameState(const std::string& filePath, GameSnapshot& snapshot, bool& hasAnyMove) {
    std::ifstream inputFile(filePath);
    if (!inputFile) {
        return false;
    }

    inputFile.seekg(0, std::ios::end);
    if (inputFile.tellg() == 0) {
        inputFile.close();
        return false;
    }
    inputFile.seekg(0, std::ios::beg);

    std::string headerLine;
    std::getline(inputFile, headerLine);
    if (headerLine.empty()) {
        inputFile.close();
        return false;
    }

    snapshot.gameStateCode = 0;
    snapshot.currentPlayerMarker = kPlayerMarker;
    snapshot.hasWinner = false;
    snapshot.isDrawGame = false;
    snapshot.winningLineStartRow = 0;
    snapshot.winningLineStartColumn = 0;
    snapshot.winningLineEndRow = 0;
    snapshot.winningLineEndColumn = 0;
    size_t historySize = 0;

    {
        std::istringstream headerStream(headerLine);
        if (!(headerStream >> snapshot.gameStateCode >> snapshot.currentPlayerMarker >> snapshot.hasWinner)) {
            inputFile.close();
            return false;
        }

        if (!(headerStream >> snapshot.isDrawGame >> snapshot.winningLineStartRow >> snapshot.winningLineStartColumn >> snapshot.winningLineEndRow >> snapshot.winningLineEndColumn >> historySize)) {
            headerStream.clear();
            headerStream.str(headerLine);
            if (!(headerStream >> snapshot.gameStateCode >> snapshot.currentPlayerMarker >> snapshot.hasWinner >> snapshot.winningLineStartRow >> snapshot.winningLineStartColumn >> snapshot.winningLineEndRow >> snapshot.winningLineEndColumn >> historySize)) {
                inputFile.close();
                return false;
            }
            snapshot.isDrawGame = false;
        }
    }

    hasAnyMove = false;
    for (int rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
        for (int columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
            int cellValue = kEmptyCellMarker;
            inputFile >> cellValue;
            if (inputFile.fail()) {
                inputFile.close();
                return false;
            }
            snapshot.boardCells[rowIndex][columnIndex] = cellValue;
            if (cellValue != kEmptyCellMarker) {
                hasAnyMove = true;
            }
        }
    }

    snapshot.moveHistory.clear();
    snapshot.moveHistory.reserve(historySize);
    for (size_t moveIndex = 0; moveIndex < historySize; ++moveIndex) {
        PersistedMove moveRecord{};
        inputFile >> moveRecord.columnIndex >> moveRecord.rowIndex >> moveRecord.playerMarker;
        if (inputFile.fail()) {
            inputFile.close();
            return false;
        }
        snapshot.moveHistory.push_back(moveRecord);
    }

    return true;
}

bool PersistenceService::SaveStats(const std::string& filePath, int playerWinCount, int aiWinCount) {
    std::ofstream outputFile(filePath);
    if (!outputFile) {
        return false;
    }

    outputFile << playerWinCount << " " << aiWinCount << "\n";
    return true;
}

bool PersistenceService::LoadStats(const std::string& filePath, int& playerWinCount, int& aiWinCount) {
    std::ifstream inputFile(filePath);
    if (!inputFile) {
        playerWinCount = 0;
        aiWinCount = 0;
        return false;
    }

    inputFile >> playerWinCount >> aiWinCount;
    if (inputFile.fail()) {
        playerWinCount = 0;
        aiWinCount = 0;
        return false;
    }

    return true;
}
