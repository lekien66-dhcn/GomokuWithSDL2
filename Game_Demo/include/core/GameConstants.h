#pragma once
#ifndef GAME_CONSTANTS_H
#define GAME_CONSTANTS_H

#include <cstdint>

using ll = int;
using score_t = long long;

constexpr ll kEmptyCellMarker = 0;
constexpr ll kPlayerMarker = 1;
constexpr ll kAiMarker = -1;

constexpr ll kBoardSize = 20;
constexpr ll kBoardRows = kBoardSize;
constexpr ll kBoardColumns = kBoardSize;
constexpr ll kCellSize = 35;
constexpr ll kWinConditionLength = 5;

constexpr ll kWindowWidth = 1280;
constexpr ll kWindowHeight = 720;
constexpr int kCursorWidth = 32;
constexpr int kCursorHeight = 32;

constexpr int kMenuButtonWidth = 200;
constexpr int kMenuButtonHeight = 50;
constexpr int kTopActionButtonWidth = 100;
constexpr int kTopActionButtonHeight = 40;
constexpr int kTopActionButtonMargin = 10;
constexpr int kUndoButtonRightOffset = 220;
constexpr int kResetButtonRightOffset = 110;

constexpr int kMaxUndoCount = 5;
constexpr int kUndoMovePairCount = 2;
constexpr int kAiTieBreakerRange = 2;
constexpr std::uint32_t kAiThinkDelayMs = 500;
constexpr std::uint32_t kWinClapDelayMs = 1000;

constexpr int kAudioFrequency = 44100;
constexpr int kAudioChannels = 2;
constexpr int kAudioChunkSize = 2048;
constexpr int kDefaultFontSize = 30;
constexpr int kAutoRendererDriverIndex = -1;
constexpr int kAnyAudioChannel = -1;
constexpr int kPlaySoundOnce = 0;
constexpr int kLoopSoundForever = -1;
constexpr int kInvalidBoardIndex = -1;
constexpr int kCursorHotspotX = 0;
constexpr int kCursorHotspotY = 0;

constexpr int kAiDirectionCount = 8;
constexpr int kAiAxisCount = 4;
constexpr int kAiScanDepth = 5;
constexpr int kScoreTableSize = 10;

constexpr char kGameWindowTitle[] = "Caro Game";
constexpr char kGameStateFilePath[] = "game_state.txt";
constexpr char kStatsFilePath[] = "stats.txt";

constexpr char kFontFilePath[] = "Calibri/calibri.ttf";
constexpr char kBackgroundImagePath[] = "assets/images/background_main_dark_warrior.jpg";
constexpr char kCursorImagePath[] = "assets/images/cursor_orange.png";

constexpr char kWinningSoundPath[] = "Sounds/winning_sound.mp3";
constexpr char kLosingSoundPath[] = "Sounds/lose_sound_effects.mp3";
constexpr char kWinningClapSoundPath[] = "Sounds/winning_sound_with_clap.mp3";
constexpr char kMenuLoopSoundPath[] = "Sounds/menu_sound.mp3";
constexpr char kPlayerMoveSoundPath[] = "Sounds/xTone.mp3";
constexpr char kAiMoveSoundPath[] = "Sounds/oTone.mp3";

constexpr char kTextStart[] = "Start";
constexpr char kTextExit[] = "Exit";
constexpr char kTextBack[] = "Back";
constexpr char kTextReset[] = "Reset";
constexpr char kTextUndo[] = "Undo";
constexpr char kTextResume[] = "Resume";
constexpr char kTextGameTitle[] = "Caro Game";
constexpr char kTextPlayerTurn[] = "Player's Turn";
constexpr char kTextAiTurn[] = "Computer's Turn";
constexpr char kTextAiThinking[] = "AI is thinking...";
constexpr char kTextDraw[] = "DRAW!";
constexpr char kTextPlayerWins[] = "PLAYER WINS!";
constexpr char kTextAiWins[] = "BOT WINS!";
constexpr char kTextPlayerSymbol[] = "X";
constexpr char kTextAiSymbol[] = "O";
constexpr char kTextStatsPlayerPrefix[] = "Player Wins: ";
constexpr char kTextStatsSeparator[] = " | AI Wins: ";
constexpr char kTextUndoPrefix[] = "Undo left: ";

constexpr char kLogSdlInitFailedPrefix[] = "SDL Init failed: ";
constexpr char kLogSdlMixerInitFailedPrefix[] = "SDL_mixer Init failed: ";
constexpr char kLogSoundLoadFailedPrefix[] = "Failed to load sound: ";
constexpr char kLogPlayerWinPrefix[] = "Player wins! playerWinCount = ";
constexpr char kLogAiWinPrefix[] = "AI wins! aiWinCount = ";
constexpr char kLogSaveGameStateFailed[] = "Failed to save game state!";
constexpr char kLogSaveStatsFailed[] = "Failed to save stats!";

constexpr int kCenterTitleOffsetY = 200;
constexpr int kCenterStatsOffsetY = 100;
constexpr int kCenterDrawOffsetY = 50;
constexpr int kCenterWinBannerOffsetY = 200;
constexpr int kWinnerBannerWidth = 300;
constexpr int kWinnerBannerHeight = 100;
constexpr int kTopStatusTextY = 10;
constexpr int kUndoInfoTextY = 60;

constexpr score_t kAttackScoreTable[kScoreTableSize] = { 0, 5, 50, 500, 5000, 50000, 1000000, 5000000, 25000000, 1000000000 };
constexpr score_t kDefenseScoreTable[kScoreTableSize] = { 0, 10, 100, 1000, 10000, 50000, 250000, 1000000, 5000000, 50000000 };

#endif