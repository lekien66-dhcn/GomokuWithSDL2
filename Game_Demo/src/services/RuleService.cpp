#include "services/RuleService.h"

#include "logic/GameLogic.h"

bool RuleService::IsPlayerWinning(const BoardState& boardState) {
    return FindWinningLine(boardState, kPlayerMarker).won;
}

bool RuleService::IsAiWinning(const BoardState& boardState) {
    return FindWinningLine(boardState, kAiMarker).won;
}

bool RuleService::IsDrawGame(const BoardState& boardState, bool hasWinner) {
    return !hasWinner && !HasAnyEmptyCell(boardState);
}

bool RuleService::ShouldEndAsDrawAfterAiTurn(const BoardState& boardState, bool hasWinner, bool aiMoved) {
    return !hasWinner && (!aiMoved || !HasAnyEmptyCell(boardState));
}

int RuleService::GetWinnerMarker(const BoardState& boardState) {
    return IsPlayerWinning(boardState) ? kPlayerMarker : kAiMarker;
}
