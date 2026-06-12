#pragma once
#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <SDL.h>
#include <cstdint>

#include "core/BoardState.h"
#include "core/GameConstants.h"

struct WinResult {
	bool won;
	ll startRow;
	ll startCol;
	ll endRow;
	ll endCol;
};

struct EvaluatedMove {
	bool found;
	ll row;
	ll col;
	score_t score;
};

WinResult FindWinningLine(const BoardState& boardState, ll playerMarker);
score_t ComputeAttackScore(const BoardState& boardState, int rowIndex, int columnIndex);
score_t ComputeDefenseScore(const BoardState& boardState, int rowIndex, int columnIndex);
EvaluatedMove ComputeBestMove(const BoardState& boardState);
bool PlaceMoveIfValid(BoardState& boardState, ll rowIndex, ll columnIndex, ll playerMarker);
bool HasAnyEmptyCell(const BoardState& boardState);
void DrawWinningLine(SDL_Renderer* renderer, ll startRow, ll startColumn, ll endRow, ll endColumn);

#endif