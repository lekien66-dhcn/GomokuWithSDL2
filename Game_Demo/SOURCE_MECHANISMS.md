# Tong hop co che source code Game_Demo (ban sau refactor)

## 1. Cau truc thu muc

- src/app: entrypoint
- src/core: bo dieu phoi game loop
- src/logic: luat + heuristic AI (khong render)
- src/render: ve ban co/quan co/text bang SDL
- src/ui: thanh phan Button
- src/services: RuleService, PersistenceService
- include/core: model + constants + interface Game
- include/logic, include/render, include/ui, include/services: API tung layer
- legacy: code cu da tach khoi luong chay hien tai

## 2. Mo hinh data trung tam

- `BoardState` la model thuoc layer core.
- Chua `cells[20][20]` va cac thao tac co ban:
  - reset
  - check in-bounds
  - check empty
  - place move
  - check con o trong
- Muc tieu: bo phu thuoc vao bien global `board`.

## 3. Luong runtime

1. `main.cpp` tao `Game` va goi `run()`.
2. `Game::init()` khoi tao SDL/video/audio/font/texture/sound.
3. Vong lap `handleEvents() -> update() -> render()`.
4. Trang thai game:
   - MENU
   - PLAYING
   - GAME_OVER

## 4. Tach trach nhiem theo layer

### 4.1 Game (orchestration)

- Xu ly event SDL.
- Dieu phoi luot player/AI.
- Quan ly UI state (menu, undo, reset, resume).
- Giu `moveHistory`, thong ke thang-thua.

### 4.2 GameLogic (pure domain logic)

- `checkWin(BoardState, player)` -> WinResult.
- `AttackPoint/DefendPoint(BoardState, row, col)`.
- `ComputeBestMove(BoardState)` -> EvaluatedMove.
- `TryPlaceMove(BoardState, row, col, player)`.
- `hasEmptyCell(BoardState)`.
- Khong phat am thanh, khong ve text, khong su dung SDL_ttf.

### 4.3 RuleService

- Goi GameLogic de dua ra ket luan o muc use-case:
  - player win
  - AI win
  - draw
  - winner marker cho UI

### 4.4 PersistenceService

- Save/load `game_state.txt` qua `GameSnapshot`.
- Save/load `stats.txt`.
- Co backward compatibility voi file state cu (khong co gameDraw field).

### 4.5 Render/UI

- `Board.cpp`: ve grid, quan co theo `BoardState`, thong bao thang.
- `Button.cpp`: render nut + hit-test chuot.

## 5. Co che AI

- Heuristic score-based.
- Moi o trong duoc cham diem:
  - `AttackPoint`
  - `DefendPoint`
- Tong diem = tan cong + phong thu.
- Chon o cao nhat, tie-break random nhe.
- Da dung kieu `score_t` (64-bit) de tranh tran so.

## 6. Co che ket qua van choi

- Win: `checkWin` quet 4 huong (ngang, doc, 2 cheo).
- Co tinh chan dau (blockCount) dung theo tung dau.
- Draw: khong co nguoi thang va het o trong.

## 7. Co che save/load

- Save snapshot:
  - state, player, gameWon, gameDraw
  - toa do duong thang
  - board matrix
  - moveHistory
- Load snapshot:
  - parse header theo format moi
  - fallback format cu
  - xac dinh `hasMove` de bat/tat Resume

## 8. Danh gia thiet ke hien tai

### Diem hop ly

- Coupling giam ro:
  - Game khong parse file truc tiep nua.
  - Rule ket qua gom ve RuleService.
  - Board model nam trong `BoardState`.
- Testability tang:
  - GameLogic da thuong mai hon cho unit test.
- Cac layer ro hon theo trach nhiem.

### Diem con nen nang cap tiep

- `Game.cpp` van la file lon, nen tach tiep:
  - InputController
  - AudioController
  - RenderController
- Persistence file text chua co version marker ro rang.
- Chua co bo unit test tu dong cho:
  - checkWin
  - compute best move
  - save/load roundtrip

## 9. Huong tiep theo de "production-ready"

1. Them test project (gtest/doctest) cho logic layer.
2. Tach `Game.cpp` thanh 2-3 module theo use-case.
3. Them version field vao `game_state.txt`.
4. Chuan hoa asset loading cho release build (path + fallback).
