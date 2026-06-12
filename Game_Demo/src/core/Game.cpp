#include "core/Game.h"

#include "core/GameConstants.h"
#include "logic/GameLogic.h"
#include "render/Board.h"
#include "services/PersistenceService.h"
#include "services/RuleService.h"

#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>

namespace {

const SDL_Color kButtonTextColorDark = { 0, 0, 0, 255 };
const SDL_Color kButtonTextColorLight = { 255, 255, 255, 255 };
const SDL_Color kButtonStartColor = { 0, 255, 0, 255 };
const SDL_Color kButtonExitColor = { 255, 0, 0, 255 };
const SDL_Color kButtonUndoColor = { 0, 255, 255, 255 };
const SDL_Color kInfoTextColor = { 255, 255, 255, 255 };
const SDL_Color kWarningTextColor = { 255, 255, 0, 255 };

constexpr int kMenuButtonLeft = (kWindowWidth - kMenuButtonWidth) / 2;
constexpr int kStartButtonTop = (kWindowHeight / 2) - 50;
constexpr int kExitButtonTop = (kWindowHeight / 2) + 20;
constexpr int kResumeButtonTop = (kWindowHeight / 2) - 120;

constexpr int kRightActionButtonLeft = kWindowWidth - kTopActionButtonMargin - kTopActionButtonWidth;
constexpr int kUndoActionButtonLeft = kRightActionButtonLeft - kTopActionButtonMargin - kTopActionButtonWidth;
constexpr int kTopActionButtonTop = kTopActionButtonMargin;
constexpr int kUndoInfoTextX = kWindowWidth - 200;

} // namespace

Game::Game()
    : gameWindow(nullptr),
      gameRenderer(nullptr),
      backgroundTexture(nullptr),
      customCursor(nullptr),
      uiFont(nullptr),
    currentGameState(GameState::Menu),
      shouldQuit(false),
      activePlayerMarker(kPlayerMarker),
      hasWinner(false),
      isDrawGame(false),
      winningLineStartRow(0),
      winningLineStartColumn(0),
      winningLineEndRow(0),
      winningLineEndColumn(0),
      isAiThinking(false),
      aiThinkStartTicks(0),
      winSoundEffect(nullptr),
      loseSoundEffect(nullptr),
      winClapSoundEffect(nullptr),
      menuLoopSoundEffect(nullptr),
      playerMoveSoundEffect(nullptr),
      aiMoveSoundEffect(nullptr),
      startMenuButton(kMenuButtonLeft, kStartButtonTop, kMenuButtonWidth, kMenuButtonHeight, kTextStart, kButtonStartColor, kButtonTextColorDark),
      exitMenuButton(kMenuButtonLeft, kExitButtonTop, kMenuButtonWidth, kMenuButtonHeight, kTextExit, kButtonExitColor, kButtonTextColorDark),
      backActionButton(kRightActionButtonLeft, kTopActionButtonTop, kTopActionButtonWidth, kTopActionButtonHeight, kTextBack, kButtonExitColor, kButtonTextColorLight),
      resetActionButton(kRightActionButtonLeft, kTopActionButtonTop, kTopActionButtonWidth, kTopActionButtonHeight, kTextReset, kButtonStartColor, kButtonTextColorDark),
      undoActionButton(kUndoActionButtonLeft, kTopActionButtonTop, kTopActionButtonWidth, kTopActionButtonHeight, kTextUndo, kButtonUndoColor, kButtonTextColorDark),
      resumeMenuButton(kMenuButtonLeft, kResumeButtonTop, kMenuButtonWidth, kMenuButtonHeight, kTextResume, kButtonUndoColor, kButtonTextColorDark),
            undoUsageCount(0),
      playerWinCount(0),
      aiWinCount(0),
            hasSavedSnapshot(false) {
    loadStats();
}

Game::~Game() {
    Mix_FreeChunk(winSoundEffect);
    Mix_FreeChunk(loseSoundEffect);
    Mix_FreeChunk(winClapSoundEffect);
    Mix_FreeChunk(menuLoopSoundEffect);
    Mix_FreeChunk(playerMoveSoundEffect);
    Mix_FreeChunk(aiMoveSoundEffect);
    Mix_CloseAudio();

    TTF_CloseFont(uiFont);
    SDL_FreeCursor(customCursor);
    SDL_DestroyTexture(backgroundTexture);
    SDL_DestroyRenderer(gameRenderer);
    SDL_DestroyWindow(gameWindow);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0 || TTF_Init() == -1 || !(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        std::cerr << kLogSdlInitFailedPrefix << SDL_GetError() << std::endl;
        return false;
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (Mix_OpenAudio(kAudioFrequency, MIX_DEFAULT_FORMAT, kAudioChannels, kAudioChunkSize) < 0) {
        std::cerr << kLogSdlMixerInitFailedPrefix << Mix_GetError() << std::endl;
        return false;
    }

    gameWindow = SDL_CreateWindow(kGameWindowTitle, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, kWindowWidth, kWindowHeight, SDL_WINDOW_SHOWN);
    if (!gameWindow) {
        return false;
    }

    gameRenderer = SDL_CreateRenderer(gameWindow, kAutoRendererDriverIndex, SDL_RENDERER_ACCELERATED);
    if (!gameRenderer) {
        return false;
    }

    uiFont = TTF_OpenFont(kFontFilePath, kDefaultFontSize);
    if (!uiFont) {
        return false;
    }

    SDL_Surface* backgroundSurface = IMG_Load(kBackgroundImagePath);
    if (!backgroundSurface) {
        return false;
    }
    backgroundTexture = SDL_CreateTextureFromSurface(gameRenderer, backgroundSurface);
    SDL_FreeSurface(backgroundSurface);
    if (!backgroundTexture) {
        return false;
    }

    SDL_Surface* cursorSourceSurface = IMG_Load(kCursorImagePath);
    if (!cursorSourceSurface) {
        return false;
    }

    SDL_Surface* scaledCursorSurface = SDL_CreateRGBSurface(0, kCursorWidth, kCursorHeight, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    if (!scaledCursorSurface) {
        SDL_FreeSurface(cursorSourceSurface);
        return false;
    }

    SDL_Rect cursorDestinationRect = { 0, 0, kCursorWidth, kCursorHeight };
    if (SDL_BlitScaled(cursorSourceSurface, NULL, scaledCursorSurface, &cursorDestinationRect) < 0) {
        SDL_FreeSurface(cursorSourceSurface);
        SDL_FreeSurface(scaledCursorSurface);
        return false;
    }

    SDL_FreeSurface(cursorSourceSurface);
    customCursor = SDL_CreateColorCursor(scaledCursorSurface, kCursorHotspotX, kCursorHotspotY);
    SDL_FreeSurface(scaledCursorSurface);
    if (!customCursor) {
        return false;
    }

    SDL_SetCursor(customCursor);

    winSoundEffect = Mix_LoadWAV(kWinningSoundPath);
    loseSoundEffect = Mix_LoadWAV(kLosingSoundPath);
    winClapSoundEffect = Mix_LoadWAV(kWinningClapSoundPath);
    menuLoopSoundEffect = Mix_LoadWAV(kMenuLoopSoundPath);
    playerMoveSoundEffect = Mix_LoadWAV(kPlayerMoveSoundPath);
    aiMoveSoundEffect = Mix_LoadWAV(kAiMoveSoundPath);

    if (!winSoundEffect || !loseSoundEffect || !winClapSoundEffect || !menuLoopSoundEffect || !playerMoveSoundEffect || !aiMoveSoundEffect) {
        std::cerr << kLogSoundLoadFailedPrefix << Mix_GetError() << std::endl;
        return false;
    }

    GameSnapshot previewSnapshot{};
    bool hasSavedMoves = false;
    hasSavedSnapshot = PersistenceService::LoadGameState(kGameStateFilePath, previewSnapshot, hasSavedMoves) && hasSavedMoves;

    return true;
}

void Game::run() {
    if (!init()) {
        return;
    }

    while (!shouldQuit) {
        handleEvents();
        update();
        render();
    }
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_QUIT) {
            if (currentGameState == GameState::Playing && !hasWinner && !isDrawGame) {
                saveGameState();
            }
            shouldQuit = true;
            continue;
        }

        if (event.type != SDL_MOUSEBUTTONDOWN) {
            continue;
        }

        const int mouseX = event.button.x;
        const int mouseY = event.button.y;

        if (currentGameState == GameState::Menu) {
            if (startMenuButton.isMouseOver(mouseX, mouseY)) {
                currentGameState = GameState::Playing;
                moveHistoryRecords.clear();
                undoUsageCount = 0;
                boardState.reset();
                hasWinner = false;
                isDrawGame = false;
                activePlayerMarker = kPlayerMarker;
                hasSavedSnapshot = false;
                Mix_HaltChannel(kAnyAudioChannel);
            }
            else if (exitMenuButton.isMouseOver(mouseX, mouseY)) {
                shouldQuit = true;
            }
            else if (hasSavedSnapshot && resumeMenuButton.isMouseOver(mouseX, mouseY)) {
                if (loadGameState()) {
                    currentGameState = GameState::Playing;
                    Mix_HaltChannel(kAnyAudioChannel);
                }
            }
            continue;
        }

        if (currentGameState == GameState::Playing && !hasWinner && !isDrawGame && !isAiThinking) {
            if (backActionButton.isMouseOver(mouseX, mouseY)) {
                saveGameState();
                currentGameState = GameState::Menu;
                Mix_PlayChannel(kAnyAudioChannel, menuLoopSoundEffect, kLoopSoundForever);
                continue;
            }

            if (undoActionButton.isMouseOver(mouseX, mouseY)) {
                undoMove();
                continue;
            }

            const int clickedRowIndex = mouseY / kCellSize;
            const int clickedColumnIndex = mouseX / kCellSize;
            if (!boardState.isCellEmpty(clickedRowIndex, clickedColumnIndex)) {
                continue;
            }

            const int playedMarker = activePlayerMarker;
            if (!PlaceMoveIfValid(boardState, clickedRowIndex, clickedColumnIndex, activePlayerMarker)) {
                continue;
            }

            const WinResult playerWinResult = FindWinningLine(boardState, activePlayerMarker);
            if (playerWinResult.won) {
                hasWinner = true;
                isDrawGame = false;
                winningLineStartRow = static_cast<int>(playerWinResult.startRow);
                winningLineStartColumn = static_cast<int>(playerWinResult.startCol);
                winningLineEndRow = static_cast<int>(playerWinResult.endRow);
                winningLineEndColumn = static_cast<int>(playerWinResult.endCol);
                currentGameState = GameState::GameOver;

                if (RuleService::IsPlayerWinning(boardState)) {
                    playerWinCount++;
                    std::cout << kLogPlayerWinPrefix << playerWinCount << std::endl;
                }
                saveStats();
                hasSavedSnapshot = false;
            }
            else if (RuleService::IsDrawGame(boardState, hasWinner)) {
                isDrawGame = true;
                currentGameState = GameState::GameOver;
                hasSavedSnapshot = false;
            }
            else {
                moveHistoryRecords.push_back({ clickedColumnIndex, clickedRowIndex, playedMarker });
                Mix_PlayChannel(kAnyAudioChannel, playerMoveSoundEffect, kPlaySoundOnce);
                activePlayerMarker = kAiMarker;
                isAiThinking = true;
                aiThinkStartTicks = SDL_GetTicks();
            }

            continue;
        }

        if (currentGameState == GameState::GameOver && resetActionButton.isMouseOver(mouseX, mouseY)) {
            boardState.reset();
            hasWinner = false;
            isDrawGame = false;
            currentGameState = GameState::Playing;
            activePlayerMarker = kPlayerMarker;
            moveHistoryRecords.clear();
            undoUsageCount = 0;
            hasSavedSnapshot = false;
        }
    }
}

void Game::update() {
    if (!isAiThinking || SDL_GetTicks() - aiThinkStartTicks < kAiThinkDelayMs) {
        return;
    }

    const EvaluatedMove aiMoveCandidate = ComputeBestMove(boardState);

    bool hasAiPlacedMove = false;
    if (aiMoveCandidate.found) {
        hasAiPlacedMove = PlaceMoveIfValid(boardState, aiMoveCandidate.row, aiMoveCandidate.col, kAiMarker);
        if (hasAiPlacedMove) {
            const WinResult aiWinResult = FindWinningLine(boardState, kAiMarker);
            if (aiWinResult.won) {
                hasWinner = true;
                isDrawGame = false;
                winningLineStartRow = static_cast<int>(aiWinResult.startRow);
                winningLineStartColumn = static_cast<int>(aiWinResult.startCol);
                winningLineEndRow = static_cast<int>(aiWinResult.endRow);
                winningLineEndColumn = static_cast<int>(aiWinResult.endCol);
            }
        }
    }

    if (hasAiPlacedMove && !hasWinner) {
        const bool isDuplicateMoveRecord = !moveHistoryRecords.empty() &&
            moveHistoryRecords.back().columnIndex == aiMoveCandidate.col &&
            moveHistoryRecords.back().rowIndex == aiMoveCandidate.row;

        if (!isDuplicateMoveRecord) {
            moveHistoryRecords.push_back({ static_cast<int>(aiMoveCandidate.col), static_cast<int>(aiMoveCandidate.row), kAiMarker });
            Mix_PlayChannel(kAnyAudioChannel, aiMoveSoundEffect, kPlaySoundOnce);
        }
    }

    isAiThinking = false;
    activePlayerMarker = kPlayerMarker;

    if (!hasWinner) {
        if (RuleService::ShouldEndAsDrawAfterAiTurn(boardState, hasWinner, hasAiPlacedMove)) {
            isDrawGame = true;
            currentGameState = GameState::GameOver;
            hasSavedSnapshot = false;
        }
        return;
    }

    currentGameState = GameState::GameOver;
    isDrawGame = false;

    if (RuleService::IsPlayerWinning(boardState)) {
        playerWinCount++;
        std::cout << kLogPlayerWinPrefix << playerWinCount << std::endl;
    }
    else {
        aiWinCount++;
        std::cout << kLogAiWinPrefix << aiWinCount << std::endl;
    }

    saveStats();
    hasSavedSnapshot = false;
}

void Game::render() {
    static bool hasPlayedResultSound = false;
    static bool hasPlayedClapSound = false;
    static Uint32 winSoundStartTicks = 0;

    SDL_SetRenderDrawColor(gameRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(gameRenderer);
    SDL_RenderCopy(gameRenderer, backgroundTexture, NULL, NULL);

    if (currentGameState == GameState::Menu) {
        renderText(kTextGameTitle, kWindowWidth / 2, kWindowHeight / 2 - kCenterTitleOffsetY, kInfoTextColor, true);
        if (hasSavedSnapshot) {
            resumeMenuButton.render(gameRenderer, uiFont);
        }
        startMenuButton.render(gameRenderer, uiFont);
        exitMenuButton.render(gameRenderer, uiFont);
        if (!Mix_Playing(kAnyAudioChannel)) {
            Mix_PlayChannel(kAnyAudioChannel, menuLoopSoundEffect, kLoopSoundForever);
        }

        const std::string statsText = std::string(kTextStatsPlayerPrefix) + std::to_string(playerWinCount) +
            std::string(kTextStatsSeparator) + std::to_string(aiWinCount);
        renderText(statsText, kWindowWidth / 2, kWindowHeight / 2 + kCenterStatsOffsetY, kInfoTextColor, true);

        hasPlayedResultSound = false;
        hasPlayedClapSound = false;
        winSoundStartTicks = 0;
    }
    else if (currentGameState == GameState::Playing || currentGameState == GameState::GameOver) {
        DrawBoardGrid(gameRenderer);
        DrawBoardPieces(gameRenderer, uiFont, boardState);

        backActionButton.render(gameRenderer, uiFont);
        if (currentGameState == GameState::Playing && !hasWinner && !isDrawGame) {
            undoActionButton.render(gameRenderer, uiFont);
        }

        if (!isDrawGame) {
            renderText(activePlayerMarker == kPlayerMarker ? kTextPlayerTurn : kTextAiTurn, kWindowWidth / 2, kTopStatusTextY, kInfoTextColor, true);
        }

        if (isAiThinking) {
            renderText(kTextAiThinking, kWindowWidth / 2, kWindowHeight / 2, kWarningTextColor, true);
        }

        if (hasWinner) {
            DrawWinningLine(gameRenderer, winningLineStartRow, winningLineStartColumn, winningLineEndRow, winningLineEndColumn);
            DrawWinnerBanner(gameRenderer, uiFont, RuleService::GetWinnerMarker(boardState));
            resetActionButton.render(gameRenderer, uiFont);

            const bool hasPlayerWon = RuleService::IsPlayerWinning(boardState);
            if (hasPlayerWon) {
                if (!hasPlayedResultSound) {
                    Mix_HaltChannel(kAnyAudioChannel);
                    Mix_PlayChannel(kAnyAudioChannel, winSoundEffect, kPlaySoundOnce);
                    winSoundStartTicks = SDL_GetTicks();
                    hasPlayedResultSound = true;
                }
                else if (!hasPlayedClapSound && SDL_GetTicks() - winSoundStartTicks >= kWinClapDelayMs) {
                    Mix_PlayChannel(kAnyAudioChannel, winClapSoundEffect, kPlaySoundOnce);
                    hasPlayedClapSound = true;
                }
            }
            else if (!hasPlayedResultSound) {
                Mix_HaltChannel(kAnyAudioChannel);
                Mix_PlayChannel(kAnyAudioChannel, loseSoundEffect, kPlaySoundOnce);
                hasPlayedResultSound = true;
            }
        }
        else if (isDrawGame) {
            resetActionButton.render(gameRenderer, uiFont);
            renderText(kTextDraw, kWindowWidth / 2, kWindowHeight / 2 - kCenterDrawOffsetY, kWarningTextColor, true);
            hasPlayedResultSound = false;
            hasPlayedClapSound = false;
            winSoundStartTicks = 0;
        }
        else {
            hasPlayedResultSound = false;
            hasPlayedClapSound = false;
            winSoundStartTicks = 0;
        }

        const std::string undoInfoText = std::string(kTextUndoPrefix) + std::to_string(kMaxUndoCount - undoUsageCount);
        renderText(undoInfoText, kUndoInfoTextX, kUndoInfoTextY, kInfoTextColor);
    }

    SDL_RenderPresent(gameRenderer);
}

void Game::renderText(const std::string& text, int xPosition, int yPosition, SDL_Color textColor, bool centerX) const {
    SDL_Surface* textSurface = TTF_RenderText_Solid(uiFont, text.c_str(), textColor);
    if (!textSurface) {
        return;
    }

    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(gameRenderer, textSurface);
    if (!textTexture) {
        SDL_FreeSurface(textSurface);
        return;
    }

    SDL_Rect destinationRect = { centerX ? xPosition - textSurface->w / 2 : xPosition, yPosition, textSurface->w, textSurface->h };
    SDL_RenderCopy(gameRenderer, textTexture, NULL, &destinationRect);
    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(textTexture);
}

void Game::undoMove() {
    if (undoUsageCount >= kMaxUndoCount || moveHistoryRecords.size() < kUndoMovePairCount) {
        return;
    }

    MoveRecord aiMoveRecord = moveHistoryRecords.back();
    boardState.clearCell(aiMoveRecord.rowIndex, aiMoveRecord.columnIndex);
    moveHistoryRecords.pop_back();

    if (!moveHistoryRecords.empty()) {
        MoveRecord playerMoveRecord = moveHistoryRecords.back();
        boardState.clearCell(playerMoveRecord.rowIndex, playerMoveRecord.columnIndex);
        moveHistoryRecords.pop_back();
    }

    undoUsageCount++;
    activePlayerMarker = kPlayerMarker;
    hasWinner = false;
    isDrawGame = false;
}

void Game::saveGameState() {
    GameSnapshot snapshot{};
    snapshot.gameStateCode = static_cast<int>(currentGameState);
    snapshot.currentPlayerMarker = activePlayerMarker;
    snapshot.hasWinner = hasWinner;
    snapshot.isDrawGame = isDrawGame;
    snapshot.winningLineStartRow = winningLineStartRow;
    snapshot.winningLineStartColumn = winningLineStartColumn;
    snapshot.winningLineEndRow = winningLineEndRow;
    snapshot.winningLineEndColumn = winningLineEndColumn;

    snapshot.moveHistory.reserve(moveHistoryRecords.size());
    for (const auto& moveRecord : moveHistoryRecords) {
        snapshot.moveHistory.push_back({ moveRecord.columnIndex, moveRecord.rowIndex, moveRecord.playerMarker });
    }

    std::memcpy(snapshot.boardCells, boardState.data(), sizeof(snapshot.boardCells));

    if (!PersistenceService::SaveGameState(kGameStateFilePath, snapshot)) {
        std::cerr << kLogSaveGameStateFailed << std::endl;
        hasSavedSnapshot = false;
        return;
    }

    hasSavedSnapshot = true;
}

bool Game::loadGameState() {
    GameSnapshot snapshot{};
    bool hasSavedMoves = false;
    if (!PersistenceService::LoadGameState(kGameStateFilePath, snapshot, hasSavedMoves)) {
        return false;
    }

    if (snapshot.gameStateCode < static_cast<int>(GameState::Menu) || snapshot.gameStateCode > static_cast<int>(GameState::GameOver)) {
        return false;
    }

    currentGameState = static_cast<GameState>(snapshot.gameStateCode);

    activePlayerMarker = snapshot.currentPlayerMarker;
    hasWinner = snapshot.hasWinner;
    isDrawGame = snapshot.isDrawGame;
    winningLineStartRow = snapshot.winningLineStartRow;
    winningLineStartColumn = snapshot.winningLineStartColumn;
    winningLineEndRow = snapshot.winningLineEndRow;
    winningLineEndColumn = snapshot.winningLineEndColumn;

    std::memcpy(boardState.data(), snapshot.boardCells, sizeof(snapshot.boardCells));

    moveHistoryRecords.clear();
    moveHistoryRecords.reserve(snapshot.moveHistory.size());
    for (const auto& persistedMove : snapshot.moveHistory) {
        moveHistoryRecords.push_back({ persistedMove.columnIndex, persistedMove.rowIndex, persistedMove.playerMarker });
    }

    hasSavedSnapshot = hasSavedMoves;
    if (hasSavedMoves) {
        undoUsageCount = 0;
        return true;
    }

    return false;
}

void Game::saveStats() {
    if (!PersistenceService::SaveStats(kStatsFilePath, playerWinCount, aiWinCount)) {
        std::cerr << kLogSaveStatsFailed << std::endl;
    }
}

void Game::loadStats() {
    PersistenceService::LoadStats(kStatsFilePath, playerWinCount, aiWinCount);
}
