#pragma once
#ifndef BOARD_H
#define BOARD_H

#include <SDL.h>
#include <SDL_ttf.h>
#include "core/BoardState.h"
#include "core/GameConstants.h"

void DrawBoardGrid(SDL_Renderer* renderer);
void DrawCenteredText(SDL_Renderer* renderer, TTF_Font* font, const char* text, ll centerX, ll centerY, SDL_Color textColor);
void DrawBoardPieces(SDL_Renderer* renderer, TTF_Font* font, const BoardState& boardState);
void DrawWinnerBanner(SDL_Renderer* renderer, TTF_Font* font, ll winnerMarker);

#endif