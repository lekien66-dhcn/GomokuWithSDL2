#pragma once
#ifndef BOARD_STATE_H
#define BOARD_STATE_H

#include <cstring>

#include "core/GameConstants.h"

struct BoardState {
    ll cellValues[kBoardSize][kBoardSize];

    BoardState() {
        reset();
    }

    void reset() {
        std::memset(cellValues, 0, sizeof(cellValues));
    }

    bool isInBounds(ll rowIndex, ll columnIndex) const {
        return rowIndex >= 0 && rowIndex < kBoardSize && columnIndex >= 0 && columnIndex < kBoardSize;
    }

    bool isCellEmpty(ll rowIndex, ll columnIndex) const {
        return isInBounds(rowIndex, columnIndex) && cellValues[rowIndex][columnIndex] == kEmptyCellMarker;
    }

    bool placeMove(ll rowIndex, ll columnIndex, ll playerMarker) {
        if (!isCellEmpty(rowIndex, columnIndex)) {
            return false;
        }
        cellValues[rowIndex][columnIndex] = playerMarker;
        return true;
    }

    void clearCell(ll rowIndex, ll columnIndex) {
        if (isInBounds(rowIndex, columnIndex)) {
            cellValues[rowIndex][columnIndex] = kEmptyCellMarker;
        }
    }

    ll (*data())[kBoardSize] {
        return cellValues;
    }

    const ll (*data() const)[kBoardSize] {
        return cellValues;
    }

    bool hasEmptyCell() const {
        for (int rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
            for (int columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
                if (cellValues[rowIndex][columnIndex] == kEmptyCellMarker) {
                    return true;
                }
            }
        }
        return false;
    }
};

#endif
