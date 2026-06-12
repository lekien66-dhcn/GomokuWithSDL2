#include "ui/Button.h"

void Button::render(SDL_Renderer* renderer, TTF_Font* font) const {
    SDL_SetRenderDrawColor(renderer, backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
    SDL_RenderFillRect(renderer, &boundsRect);

    SDL_Surface* labelSurface = TTF_RenderText_Solid(font, labelText.c_str(), labelColor);
    if (!labelSurface) {
        return;
    }

    SDL_Texture* labelTexture = SDL_CreateTextureFromSurface(renderer, labelSurface);
    if (!labelTexture) {
        SDL_FreeSurface(labelSurface);
        return;
    }

    SDL_Rect labelDestinationRect = {
        boundsRect.x + (boundsRect.w - labelSurface->w) / 2,
        boundsRect.y + (boundsRect.h - labelSurface->h) / 2,
        labelSurface->w,
        labelSurface->h
    };
    SDL_RenderCopy(renderer, labelTexture, NULL, &labelDestinationRect);

    SDL_FreeSurface(labelSurface);
    SDL_DestroyTexture(labelTexture);
}

bool Button::isMouseOver(int mouseX, int mouseY) const {
    return mouseX >= boundsRect.x && mouseX <= boundsRect.x + boundsRect.w &&
           mouseY >= boundsRect.y && mouseY <= boundsRect.y + boundsRect.h;
}