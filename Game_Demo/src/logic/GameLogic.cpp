#include "logic/GameLogic.h"

#include <cstdlib>

namespace {

bool IsWithinBoard(ll rowIndex, ll columnIndex) {
    return rowIndex >= 0 && rowIndex < kBoardSize && columnIndex >= 0 && columnIndex < kBoardSize;
}

bool IsOutOfBoard(ll rowIndex, ll columnIndex) {
    return rowIndex < 0 || columnIndex < 0 || rowIndex >= kBoardRows || columnIndex >= kBoardColumns;
}

const SDL_Color kWinningLineColor = { 255, 0, 0, 255 };

} // namespace

WinResult FindWinningLine(const BoardState& boardState, ll playerMarker) {
    for (ll rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
        for (ll columnIndex = 0; columnIndex <= kBoardSize - kWinConditionLength; ++columnIndex) {
            bool hasLine = true;
            for (ll offset = 0; offset < kWinConditionLength; ++offset) {
                if (boardState.cellValues[rowIndex][columnIndex + offset] != playerMarker) {
                    hasLine = false;
                    break;
                }
            }
            if (hasLine) {
                ll blockedEndCount = 0;
                if (columnIndex > 0 && boardState.cellValues[rowIndex][columnIndex - 1] != kEmptyCellMarker && boardState.cellValues[rowIndex][columnIndex - 1] != playerMarker) {
                    blockedEndCount++;
                }
                if (columnIndex + kWinConditionLength < kBoardSize && boardState.cellValues[rowIndex][columnIndex + kWinConditionLength] != kEmptyCellMarker && boardState.cellValues[rowIndex][columnIndex + kWinConditionLength] != playerMarker) {
                    blockedEndCount++;
                }
                if (blockedEndCount < 2) {
                    return { true, rowIndex, columnIndex, rowIndex, columnIndex + kWinConditionLength - 1 };
                }
            }
        }
    }

    for (ll rowIndex = 0; rowIndex <= kBoardSize - kWinConditionLength; ++rowIndex) {
        for (ll columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
            bool hasLine = true;
            for (ll offset = 0; offset < kWinConditionLength; ++offset) {
                if (boardState.cellValues[rowIndex + offset][columnIndex] != playerMarker) {
                    hasLine = false;
                    break;
                }
            }
            if (hasLine) {
                ll blockedEndCount = 0;
                if (rowIndex > 0 && boardState.cellValues[rowIndex - 1][columnIndex] != kEmptyCellMarker && boardState.cellValues[rowIndex - 1][columnIndex] != playerMarker) {
                    blockedEndCount++;
                }
                if (rowIndex + kWinConditionLength < kBoardSize && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex] != kEmptyCellMarker && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex] != playerMarker) {
                    blockedEndCount++;
                }
                if (blockedEndCount < 2) {
                    return { true, rowIndex, columnIndex, rowIndex + kWinConditionLength - 1, columnIndex };
                }
            }
        }
    }

    for (ll rowIndex = 0; rowIndex <= kBoardSize - kWinConditionLength; ++rowIndex) {
        for (ll columnIndex = 0; columnIndex <= kBoardSize - kWinConditionLength; ++columnIndex) {
            bool hasLine = true;
            for (ll offset = 0; offset < kWinConditionLength; ++offset) {
                if (boardState.cellValues[rowIndex + offset][columnIndex + offset] != playerMarker) {
                    hasLine = false;
                    break;
                }
            }
            if (hasLine) {
                ll blockedEndCount = 0;
                if (IsWithinBoard(rowIndex - 1, columnIndex - 1) && boardState.cellValues[rowIndex - 1][columnIndex - 1] != kEmptyCellMarker && boardState.cellValues[rowIndex - 1][columnIndex - 1] != playerMarker) {
                    blockedEndCount++;
                }
                if (IsWithinBoard(rowIndex + kWinConditionLength, columnIndex + kWinConditionLength) && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex + kWinConditionLength] != kEmptyCellMarker && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex + kWinConditionLength] != playerMarker) {
                    blockedEndCount++;
                }
                if (blockedEndCount < 2) {
                    return { true, rowIndex, columnIndex, rowIndex + kWinConditionLength - 1, columnIndex + kWinConditionLength - 1 };
                }
            }
        }
    }

    for (ll rowIndex = 0; rowIndex <= kBoardSize - kWinConditionLength; ++rowIndex) {
        for (ll columnIndex = kWinConditionLength - 1; columnIndex < kBoardSize; ++columnIndex) {
            bool hasLine = true;
            for (ll offset = 0; offset < kWinConditionLength; ++offset) {
                if (boardState.cellValues[rowIndex + offset][columnIndex - offset] != playerMarker) {
                    hasLine = false;
                    break;
                }
            }
            if (hasLine) {
                ll blockedEndCount = 0;
                if (IsWithinBoard(rowIndex - 1, columnIndex + 1) && boardState.cellValues[rowIndex - 1][columnIndex + 1] != kEmptyCellMarker && boardState.cellValues[rowIndex - 1][columnIndex + 1] != playerMarker) {
                    blockedEndCount++;
                }
                if (IsWithinBoard(rowIndex + kWinConditionLength, columnIndex - kWinConditionLength) && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex - kWinConditionLength] != kEmptyCellMarker && boardState.cellValues[rowIndex + kWinConditionLength][columnIndex - kWinConditionLength] != playerMarker) {
                    blockedEndCount++;
                }
                if (blockedEndCount < 2) {
                    return { true, rowIndex, columnIndex, rowIndex + kWinConditionLength - 1, columnIndex - kWinConditionLength + 1 };
                }
            }
        }
    }

    return { false, 0, 0, 0, 0 };
}

score_t ComputeAttackScore(const BoardState& boardState, int rowIndex, int columnIndex) {
    const int directionRows[kAiDirectionCount] = { 1, 0, 1, 1, -1, 0, -1, -1 };
    const int directionColumns[kAiDirectionCount] = { 0, 1, 1, -1, 0, -1, -1, 1 };
    int allyCountPerAxis[kAiAxisCount] = {};
    int enemyCountPerAxis[kAiAxisCount] = {};
    int blockedCountPerAxis[kAiAxisCount] = {};

    for (int directionIndex = 0; directionIndex < kAiDirectionCount; directionIndex++) {
        for (int step = 1; step <= kAiScanDepth; step++) {
            const int scanRow = rowIndex + step * directionRows[directionIndex];
            const int scanColumn = columnIndex + step * directionColumns[directionIndex];

            if (IsOutOfBoard(scanRow, scanColumn)) {
                blockedCountPerAxis[directionIndex % kAiAxisCount]++;
                break;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kEmptyCellMarker) {
                break;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kAiMarker) {
                allyCountPerAxis[directionIndex % kAiAxisCount]++;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kPlayerMarker) {
                enemyCountPerAxis[directionIndex % kAiAxisCount]++;
                break;
            }
        }
    }

    score_t totalAttackScore = 0;
    for (int axisIndex = 0; axisIndex < kAiAxisCount; axisIndex++) {
        score_t axisScore = kAttackScoreTable[allyCountPerAxis[axisIndex]];
        if (allyCountPerAxis[axisIndex] == 4) {
            axisScore = kAttackScoreTable[kScoreTableSize - 1];
        }
        if (enemyCountPerAxis[axisIndex] == 1 || blockedCountPerAxis[axisIndex] == 1) {
            axisScore /= 2;
        }
        if (enemyCountPerAxis[axisIndex] == 1 && allyCountPerAxis[axisIndex] < 4 && blockedCountPerAxis[axisIndex] == 1) {
            axisScore = 0;
        }
        if (enemyCountPerAxis[axisIndex] == 2) {
            axisScore = 0;
        }
        totalAttackScore += axisScore;
    }

    return totalAttackScore;
}

score_t ComputeDefenseScore(const BoardState& boardState, int rowIndex, int columnIndex) {
    const int directionRows[kAiDirectionCount] = { 1, 0, 1, 1, -1, 0, -1, -1 };
    const int directionColumns[kAiDirectionCount] = { 0, 1, 1, -1, 0, -1, -1, 1 };
    int allyCountPerAxis[kAiAxisCount] = {};
    int enemyCountPerAxis[kAiAxisCount] = {};
    int blockedCountPerAxis[kAiAxisCount] = {};

    for (int directionIndex = 0; directionIndex < kAiDirectionCount; directionIndex++) {
        for (int step = 1; step <= kAiScanDepth; step++) {
            const int scanRow = rowIndex + step * directionRows[directionIndex];
            const int scanColumn = columnIndex + step * directionColumns[directionIndex];

            if (IsOutOfBoard(scanRow, scanColumn)) {
                blockedCountPerAxis[directionIndex % kAiAxisCount]++;
                break;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kEmptyCellMarker) {
                break;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kPlayerMarker) {
                enemyCountPerAxis[directionIndex % kAiAxisCount]++;
            }
            if (boardState.cellValues[scanRow][scanColumn] == kAiMarker) {
                allyCountPerAxis[directionIndex % kAiAxisCount]++;
                break;
            }
        }
    }

    score_t totalDefenseScore = 0;
    for (int axisIndex = 0; axisIndex < kAiAxisCount; axisIndex++) {
        score_t axisScore = kDefenseScoreTable[enemyCountPerAxis[axisIndex]];
        if (enemyCountPerAxis[axisIndex] == 4) {
            axisScore = kDefenseScoreTable[kScoreTableSize - 1];
        }
        if (allyCountPerAxis[axisIndex] == 1 || blockedCountPerAxis[axisIndex] == 1) {
            axisScore /= 2;
        }
        if (allyCountPerAxis[axisIndex] == 1 && enemyCountPerAxis[axisIndex] < 4 && blockedCountPerAxis[axisIndex] == 1) {
            axisScore = 0;
        }
        if (allyCountPerAxis[axisIndex] == 2) {
            axisScore = 0;
        }
        totalDefenseScore += axisScore;
    }

    return totalDefenseScore;
}

EvaluatedMove ComputeBestMove(const BoardState& boardState) {
    EvaluatedMove bestMove{ false, -1, -1, -kDefenseScoreTable[kScoreTableSize - 1] };

    for (int rowIndex = 0; rowIndex < kBoardRows; rowIndex++) {
        for (int columnIndex = 0; columnIndex < kBoardColumns; columnIndex++) {
            if (boardState.cellValues[rowIndex][columnIndex] == kEmptyCellMarker) {
                const int randomTieBreaker = rand() % kAiTieBreakerRange;
                const score_t candidateScore = ComputeAttackScore(boardState, rowIndex, columnIndex) + ComputeDefenseScore(boardState, rowIndex, columnIndex);
                if (!bestMove.found || bestMove.score < candidateScore || (bestMove.score == candidateScore && randomTieBreaker == 0)) {
                    bestMove = { true, rowIndex, columnIndex, candidateScore };
                }
            }
        }
    }

    return bestMove;
}

bool PlaceMoveIfValid(BoardState& boardState, ll rowIndex, ll columnIndex, ll playerMarker) {
    return boardState.placeMove(rowIndex, columnIndex, playerMarker);
}

bool HasAnyEmptyCell(const BoardState& boardState) {
    return boardState.hasEmptyCell();
}

void DrawWinningLine(SDL_Renderer* renderer, ll startRow, ll startColumn, ll endRow, ll endColumn) {
    SDL_SetRenderDrawColor(renderer, kWinningLineColor.r, kWinningLineColor.g, kWinningLineColor.b, kWinningLineColor.a);
    SDL_RenderDrawLine(renderer,
        startColumn * kCellSize + kCellSize / 2, startRow * kCellSize + kCellSize / 2,
        endColumn * kCellSize + kCellSize / 2, endRow * kCellSize + kCellSize / 2);
}
