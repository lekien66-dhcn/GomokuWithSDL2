#pragma once
#include <Windows.h>
#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>
#include <SDL_render.h>
#include <tuple>
#include <SDL_surface.h>
#include <cstdlib> // for rand()
#include <ctime> // for time()
#undef main
using namespace std;
typedef int ll;

const ll MaxN = 20; // Giả định kích thước tối đa của bàn cờ
const ll Row = 20;   // Số hàng của bàn cờ
const ll Column = 20; // Số cột của bàn cờ
const int CURSOR_WIDTH = 32; // Đặt kích thước mong muốn cho con trỏ
const int CURSOR_HEIGHT = 32; // Đặt kích thước mong muốn cho con trỏ
ll Result = 0;

const ll AttackArr[10] = { 0, 3, 24, 192, 1536, 12288, 98304, 531441, 4782969, 500000000 };
const ll DefendArr[10] = { 0, 2, 18, 140, 800, 8000, 70569, 350000, 30000000, 300000000 };

struct Point {
    ll x, y;
    Point(ll x_, ll y_) {
        x = x_;
        y = y_;
    }
};

const ll WINDOW_WIDTH = 1280;
const ll WINDOW_HEIGHT = 720;
const ll CELL_SIZE = 35;
const ll BOARD_SIZE = 20;
const ll WIN_CONDITION = 5;
ll board[BOARD_SIZE][BOARD_SIZE];

ll tX[8] = { 1, 0, 1, 1, -1, 0, -1, -1 };
ll tY[8] = { 0, 1, 1, -1, 0, -1, -1, 1 };