#pragma once
#ifndef RULE_SERVICE_H
#define RULE_SERVICE_H

#include "core/BoardState.h"

class RuleService {
public:
    static bool IsPlayerWinning(const BoardState& boardState);
    static bool IsAiWinning(const BoardState& boardState);
    static bool IsDrawGame(const BoardState& boardState, bool hasWinner);
    static bool ShouldEndAsDrawAfterAiTurn(const BoardState& boardState, bool hasWinner, bool aiMoved);
    static int GetWinnerMarker(const BoardState& boardState);
};

#endif
