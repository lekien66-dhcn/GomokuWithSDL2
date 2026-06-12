#pragma once
#ifndef BUTTON_H
#define BUTTON_H
#include <SDL.h>
#include <SDL_ttf.h>
#include <string>

struct Button {
    SDL_Rect boundsRect;
    std::string labelText;
    SDL_Color backgroundColor;
    SDL_Color labelColor;

    Button(int xPosition, int yPosition, int width, int height, const std::string& textLabel, SDL_Color buttonBackgroundColor, SDL_Color buttonLabelColor)
        : boundsRect{ xPosition, yPosition, width, height },
          labelText(textLabel),
          backgroundColor(buttonBackgroundColor),
          labelColor(buttonLabelColor) {}

    void render(SDL_Renderer* renderer, TTF_Font* font) const;
    bool isMouseOver(int mouseX, int mouseY) const;
};

#endif