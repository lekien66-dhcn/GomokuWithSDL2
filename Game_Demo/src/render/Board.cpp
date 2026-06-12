#include "render/Board.h"

namespace {

const SDL_Color kGridBackgroundColor = { 255, 255, 255, 255 };
const SDL_Color kCellFillColor = { 0, 0, 0, 255 };
const SDL_Color kCellBorderColor = { 128, 128, 128, 51 };
const SDL_Color kPlayerPieceColor = { 255, 0, 0, 255 };
const SDL_Color kAiPieceColor = { 0, 0, 255, 255 };
const SDL_Color kWinnerBannerColor = { 76, 187, 23, 255 };

} // namespace

void DrawBoardGrid(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, kGridBackgroundColor.r, kGridBackgroundColor.g, kGridBackgroundColor.b, kGridBackgroundColor.a);

    for (int rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
        for (int columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
            SDL_Rect cellRect = { columnIndex * kCellSize, rowIndex * kCellSize, kCellSize, kCellSize };
            SDL_SetRenderDrawColor(renderer, kCellFillColor.r, kCellFillColor.g, kCellFillColor.b, kCellFillColor.a);
            SDL_RenderFillRect(renderer, &cellRect);
            SDL_SetRenderDrawColor(renderer, kCellBorderColor.r, kCellBorderColor.g, kCellBorderColor.b, kCellBorderColor.a);
            SDL_RenderDrawRect(renderer, &cellRect);
        }
    }

    SDL_SetRenderDrawColor(renderer, kCellFillColor.r, kCellFillColor.g, kCellFillColor.b, kCellFillColor.a);
    for (int lineIndex = 0; lineIndex <= kBoardSize; ++lineIndex) {
        SDL_RenderDrawLine(renderer, lineIndex * kCellSize, 0, lineIndex * kCellSize, kBoardSize * kCellSize);
        SDL_RenderDrawLine(renderer, 0, lineIndex * kCellSize, kBoardSize * kCellSize, lineIndex * kCellSize);
    }
}

void DrawCenteredText(SDL_Renderer* renderer, TTF_Font* font, const char* text, ll centerX, ll centerY, SDL_Color textColor) {
    SDL_Surface* textSurface = TTF_RenderText_Solid(font, text, textColor);
    if (!textSurface) {
        return;
    }

    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (!textTexture) {
        SDL_FreeSurface(textSurface);
        return;
    }

    SDL_Rect destinationRect = {
        centerX - textSurface->w / 2,
        centerY - textSurface->h / 2,
        textSurface->w,
        textSurface->h
    };
    SDL_RenderCopy(renderer, textTexture, NULL, &destinationRect);

    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(textTexture);
}

void DrawBoardPieces(SDL_Renderer* renderer, TTF_Font* font, const BoardState& boardState) {
    for (ll rowIndex = 0; rowIndex < kBoardSize; ++rowIndex) {
        for (ll columnIndex = 0; columnIndex < kBoardSize; ++columnIndex) {
            const ll centerX = columnIndex * kCellSize + kCellSize / 2;
            const ll centerY = rowIndex * kCellSize + kCellSize / 2;

            if (boardState.cellValues[rowIndex][columnIndex] == kPlayerMarker) {
                DrawCenteredText(renderer, font, kTextPlayerSymbol, centerX, centerY, kPlayerPieceColor);
            }
            else if (boardState.cellValues[rowIndex][columnIndex] == kAiMarker) {
                DrawCenteredText(renderer, font, kTextAiSymbol, centerX, centerY, kAiPieceColor);
            }
        }
    }
}

void DrawWinnerBanner(SDL_Renderer* renderer, TTF_Font* font, ll winnerMarker) {
    const char* bannerText = (winnerMarker == kPlayerMarker) ? kTextPlayerWins : kTextAiWins;

    SDL_Surface* bannerSurface = TTF_RenderText_Solid(font, bannerText, kWinnerBannerColor);
    if (!bannerSurface) {
        return;
    }

    SDL_Texture* bannerTexture = SDL_CreateTextureFromSurface(renderer, bannerSurface);
    if (!bannerTexture) {
        SDL_FreeSurface(bannerSurface);
        return;
    }

    SDL_Rect bannerRect = {
        kWindowWidth / 2,
        kWindowHeight / 2 - kCenterWinBannerOffsetY,
        kWinnerBannerWidth,
        kWinnerBannerHeight
    };

    SDL_RenderCopy(renderer, bannerTexture, NULL, &bannerRect);
    SDL_FreeSurface(bannerSurface);
    SDL_DestroyTexture(bannerTexture);
}
