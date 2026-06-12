#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>
#include <SDL_mixer.h> // Thêm SDL_mixer
#include "core/BoardState.h"
#include "ui/Button.h"
#include <string>
#include <vector>

class Game {
public:
    Game();
    ~Game();
    bool init();
    void run();

    void saveGameState();
    bool loadGameState();
    void saveStats();
    void loadStats();

private:
    enum class GameState { Menu, Playing, GameOver };

    SDL_Window* gameWindow;
    SDL_Renderer* gameRenderer;
    SDL_Texture* backgroundTexture;
    SDL_Cursor* customCursor;
    TTF_Font* uiFont;
    BoardState boardState;
    GameState currentGameState;
    bool shouldQuit;
    int activePlayerMarker;
    bool hasWinner;
    bool isDrawGame;
    int winningLineStartRow;
    int winningLineStartColumn;
    int winningLineEndRow;
    int winningLineEndColumn;
    bool isAiThinking;
    Uint32 aiThinkStartTicks;

    Mix_Chunk* winSoundEffect;
    Mix_Chunk* loseSoundEffect;
    Mix_Chunk* winClapSoundEffect;
    Mix_Chunk* menuLoopSoundEffect;
    Mix_Chunk* playerMoveSoundEffect;
    Mix_Chunk* aiMoveSoundEffect;

    Button startMenuButton;
    Button exitMenuButton;
    Button backActionButton;
    Button resetActionButton;
    Button undoActionButton;

    struct MoveRecord {
        int columnIndex;
        int rowIndex;
        int playerMarker;
    };
    std::vector<MoveRecord> moveHistoryRecords;
    int undoUsageCount;

    void handleEvents();
    void update();
    void render();
    void renderText(const std::string& text, int xPosition, int yPosition, SDL_Color textColor, bool centerX = false) const;
    void undoMove();

    Button resumeMenuButton;
    int playerWinCount;
    int aiWinCount;
    bool hasSavedSnapshot;
};

#endif