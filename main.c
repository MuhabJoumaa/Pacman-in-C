#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define OX 20
#define OY 22
#define MAP_SIZE 21
#define COIN_COUNT 100
#define COIN_SIZE 20
#define GRID_WIDTH 20
#define GRID_HEIGHT 20
#define GHOST_SPEED_SEC 2
#define GHOST_COUNT 6

int ghosts[GHOST_COUNT][2];
int coins[COIN_COUNT][150];
UINT_PTR ghostTimerId = 0;
UINT_PTR coinTimerId = 0;
UINT_PTR butTimerId;
COLORREF GREEN_BRUSH = RGB(0, 255, 0);
COLORREF coinColor = RGB(255, 255, 0);

int score = 0;
int playerX;
int playerY;
int prevGhostX = -1;
int prevGhostY = -1;
int prevPlayerY = -1;
int prevPlayerX = -1;
int cellWidth;
int cellHeight;
int distance;
int cellSize = 30;
int numRows = OY;
int numCols = OX;
int coinX;
int coinY;
int currentRow = 0;
int ghostX;
int ghostY;
int FLAG = 0;
int k;
BOOL gameStarted = FALSE;
HWND button_start, button_exit, button_about;
BOOL collisionDetected = FALSE;

int gameField[OY][OX] = {
    {1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,1,1,1,1,0},
    {1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,1,1,1,1,0},
    {1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,1,0,0,0,0},
    {1,1,1,1,1,1,1,1,1,0,1,0,1,1,1,0,1,1,1,1},
    {1,1,1,1,1,1,1,0,0,0,0,0,0,0,1,0,1,1,1,1},
    {1,1,1,1,1,1,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,0,0,0,0,0,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,0,0,0,0,1,1,1,0,1,0,1,1,1,0,0,0,0,0},
    {1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1}
};

int gamenewField[OY][OX] = {
    {1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0},
    {1,0,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0},
    {1,0,0,0,0,0,1,0,0,0,1,0,0,0,1,1,0,0,0,0},
    {1,1,1,1,1,0,1,1,1,0,1,0,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,0,1,0,0,0,0,0,0,0,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,0,1,1,1,1,1,0,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,0,1,1,1,1,1,0,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,0,0,0,0,0,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0},
    {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,0},
    {1,0,0,0,0,0,1,1,1,0,1,0,1,1,1,0,0,0,0,0},
    {1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,0,1,1,1,1}
};

void ClearCell(HDC hdc, int x, int y, int cellSize) {
    int x1 = x * cellSize;
    int y1 = y * cellSize;
    RECT rect = { x1, y1, x1 + cellSize, y1 + cellSize };
    FillRect(hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));
    FrameRect(hdc, &rect, (HBRUSH)GetStockObject(BLACK_BRUSH));
}

void generatePlayer() {
    while (1) {
        int player_X = rand() % OX;
        int player_Y = rand() % OY;
        if (gameField[player_Y][player_X] == 0) {
            playerX = player_X;
            playerY = player_Y;
            break;
        }
    }
}

void initializeCoins() {
    for (int i = 0; i < COIN_COUNT; i++) {
        coins[i][0] = -1;
        coins[i][1] = -1;
    }
}

void RedrawGameField(HDC hdc, HWND hwnd) {
    RECT clientRect;
    GetClientRect(hwnd, &clientRect);
    FillRect(hdc, &clientRect, (HBRUSH)GetStockObject(WHITE_BRUSH));
}

void button(BOOL status) {
    if (status == FALSE) {
        ShowWindow(button_start, SW_SHOW);
        ShowWindow(button_exit, SW_SHOW);
        ShowWindow(button_about, SW_SHOW);
    } else {
        ShowWindow(button_start, SW_HIDE);
        ShowWindow(button_exit, SW_HIDE);
        ShowWindow(button_about, SW_HIDE);
    }
}

void generateCoins() {
    int generatedCoins = 0;
    for (int i = 0; i < COIN_COUNT; i++) {
        if (coins[i][0] == -1 && coins[i][1] == -1) {
            while (generatedCoins < COIN_COUNT) {
                int coinX = rand() % OX;
                int coinY = rand() % OY;
                if (gameField[coinY][coinX] == 0) {
                    int coinExists = 0;
                    for (int j = 0; j < COIN_COUNT; j++) {
                        if (coins[j][0] == coinX && coins[j][1] == coinY) {
                            coinExists = 1;
                            break;
                        }
                    }
                    if (!coinExists) {
                        coins[i][0] = coinX;
                        coins[i][1] = coinY;
                        generatedCoins++;
                        break;
                    }
                }
            }
        }
    }
}

void generateGhosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int ghost_X = rand() % OX;
        int ghost_Y = rand() % 5;
        ghosts[i][0] = ghost_X;
        ghosts[i][1] = ghost_Y;
    }
}

void GenerateNewRow(int playerY) {
    if (playerY < 10) {
        for (int row = numRows - 1; row > 0; row--) {
            for (int col = 0; col < numCols; col++) {
                gameField[row][col] = gameField[row - 1][col];
            }
        }

        for (int col = 0; col < numCols; col++) {
            gameField[0][col] = gamenewField[currentRow][col];
        }

        currentRow = (currentRow + 1) % OY;

        for (int i = 0; i < COIN_COUNT; i++) {
            if (coins[i][1] < numRows - 1) {
                coins[i][1]++;
            } else {
                coins[i][0] = -1;
                coins[i][1] = -1;
            }
        }

        for (int i = 0; i < GHOST_COUNT; i++) {
            if (ghosts[i][1] < numRows - 1) {
                ghosts[i][1]++;
            } else {
                ghosts[i][0] = rand() % OX;
                ghosts[i][1] = rand() % 10;
            }
        }

        generateCoins();
    }
}

void DrawGameField(HDC hdc, HWND hwnd) {
    if (!gameStarted) return;
    
    if (FLAG == 0) {
        generatePlayer();
        generateGhosts();
        FLAG = 1;
    }

    int coinsLeft = COIN_COUNT;
    for (int i = 0; i < COIN_COUNT; i++) {
        if (coins[i][0] == -1) {
            coinsLeft--;
        }
    }
    k = coinsLeft;

    RECT coinsLeftRect = { cellSize * numCols, 0, cellSize * numCols + cellSize * 2, cellSize };
    wchar_t coinsLeftStr[10];
    swprintf(coinsLeftStr, 10, L"%d", coinsLeft);
    DrawText(hdc, coinsLeftStr, -1, &coinsLeftRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    RECT textRect = { cellSize * numCols, cellSize, cellSize * numCols + cellSize * 2, cellSize * 2 };
    DrawText(hdc, L"Coins", -1, &textRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    RECT scoreRect = { cellSize * numCols, cellSize * 2, cellSize * numCols + cellSize * 2, cellSize * 3 };
    wchar_t scoreStr[20];
    swprintf(scoreStr, 20, L"Score: %d", score);
    DrawText(hdc, scoreStr, -1, &scoreRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    for (int row = 0; row < numRows; row++) {
        for (int col = 0; col < numCols; col++) {
            int x = col * cellSize;
            int y = row * cellSize;
            int width = cellSize;
            int height = cellSize;
            RECT cellRect = { x, y, x + width, y + height };

            if (gameField[row][col] == 0) {
                ClearCell(hdc, col, row, cellSize);
            }

            if (row == playerY && col == playerX) {
                FillRect(hdc, &cellRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
            } else {
                for (int i = 0; i < GHOST_COUNT; i++) {
                    if (row == ghosts[i][1] && col == ghosts[i][0]) {
                        HBRUSH ghostBrush = CreateSolidBrush(RGB(255, 0, 0));
                        SelectObject(hdc, ghostBrush);
                        Ellipse(hdc, cellRect.left, cellRect.top, cellRect.right, cellRect.bottom);
                        DeleteObject(ghostBrush);
                    }
                }
                if (gameField[row][col] == 1) {
                    FillRect(hdc, &cellRect, (HBRUSH)GetStockObject(GRAY_BRUSH));
                } else {
                    FrameRect(hdc, &cellRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
                }
            }

            if (row == playerY && col == playerX) {
                if (prevPlayerX != -1 && prevPlayerY != -1) {
                }
                prevPlayerY = playerY;
                prevPlayerX = playerX;
            }

            for (int i = 0; i < COIN_COUNT; i++) {
                if (coins[i][0] == col && coins[i][1] == row) {
                    if (!(playerX == col && playerY == row)) {
                        int coinX = x + width / 2;
                        int coinY = y + height / 2;
                        HBRUSH coinBrush = CreateSolidBrush(coinColor);
                        SelectObject(hdc, coinBrush);
                        Ellipse(hdc, coinX - COIN_SIZE / 2, coinY - COIN_SIZE / 2, 
                               coinX + COIN_SIZE / 2, coinY + COIN_SIZE / 2);
                        DeleteObject(coinBrush);
                    } else {
                        checkCoinCollected(playerX, playerY);
                    }
                }
            }
        }
    }
}

void DrawFullGameField(HDC hdc, HWND hwnd) {
    for (int row = 0; row < numRows; row++) {
        for (int col = 0; col < numCols; col++) {
            int x = col * cellSize;
            int y = row * cellSize;
            int width = cellSize;
            int height = cellSize;
            RECT cellRect = { x, y, x + width, y + height };

            if (gameField[row][col] == 1) {
                FillRect(hdc, &cellRect, (HBRUSH)GetStockObject(GRAY_BRUSH));
            } else if (gameField[row][col] == 0) {
                FrameRect(hdc, &cellRect, (HBRUSH)GetStockObject(BLACK_BRUSH));
            }
        }
    }
}

void CheckCollisionWithGhost(int ghostX, int ghostY) {
    int distance = abs(playerX - ghostX) + abs(playerY - ghostY);
    HWND hwnd = GetParent(button_start);
    HDC hdc = GetDC(hwnd);
    
    if (distance == 0 && !collisionDetected) {
        collisionDetected = TRUE;
        MessageBox(NULL, L"You collided with a ghost! Game over.", L"Warning", MB_OK);
        gameStarted = FALSE;
        score = 0;
        FLAG = 0;
        currentRow = 0;

        InvalidateRect(hwnd, NULL, TRUE);
        UpdateWindow(hwnd);

        initializeCoins();
        generateCoins();

        generatePlayer();
        generateGhosts();

        RedrawGameField(hdc, hwnd);
        button(gameStarted);

        ReleaseDC(hwnd, hdc);
    }
}

int checkCoinCollected(int playerX, int playerY) {
    for (int i = 0; i < COIN_COUNT; i++) {
        if (coins[i][0] == playerX && coins[i][1] == playerY) {
            coins[i][0] = -1;
            score += 10;
            return 1;
        }
    }
    return 0;
}

void moveGhosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int ghostX = ghosts[i][0];
        int ghostY = ghosts[i][1];
        int distance = abs(playerX - ghostX) + abs(playerY - ghostY);

        if (distance <= 5) {
            if (playerX > ghostX && gameField[ghostY][ghostX + 1] == 0) {
                ghosts[i][0]++;
            } else if (playerX < ghostX && gameField[ghostY][ghostX - 1] == 0) {
                ghosts[i][0]--;
            } else if (playerY > ghostY && gameField[ghostY + 1][ghostX] == 0) {
                ghosts[i][1]++;
            } else if (playerY < ghostY && gameField[ghostY - 1][ghostX] == 0) {
                ghosts[i][1]--;
            }
        } else {
            if (gameField[ghostY][ghostX + 1] == 0) {
                ghosts[i][0]++;
            } else if (gameField[ghostY][ghostX - 1] == 0) {
                ghosts[i][0]--;
            }
        }
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            RECT windowRect;
            GetClientRect(hwnd, &windowRect);
            
            int windowWidth = windowRect.right - windowRect.left;
            int windowHeight = windowRect.bottom - windowRect.top;

            cellWidth = windowWidth / OX;
            cellHeight = windowHeight / OY;

            int buttonWidth = 100;
            int buttonHeight = 30;
            int buttonX = (windowWidth - buttonWidth) / 2;
            int buttonY = (windowHeight - buttonHeight) / 2;

            button_start = CreateWindow(L"BUTTON", L"Start",
                WS_VISIBLE | WS_CHILD,
                buttonX, buttonY, buttonWidth, buttonHeight,
                hwnd, (HMENU)1, NULL, NULL);
            button_exit = CreateWindow(L"BUTTON", L"Exit",
                WS_VISIBLE | WS_CHILD,
                buttonX, buttonY + 40, buttonWidth, buttonHeight,
                hwnd, (HMENU)2, NULL, NULL);
            button_about = CreateWindow(L"BUTTON", L"About",
                WS_VISIBLE | WS_CHILD,
                buttonX, buttonY + 80, buttonWidth, buttonHeight,
                hwnd, (HMENU)3, NULL, NULL);
            break;
        }

        case WM_COMMAND: {
            if (LOWORD(wParam) == 1) {
                gameStarted = TRUE;
                collisionDetected = FALSE;
                score = 0;
                FLAG = 0;
                currentRow = 0;
                button(gameStarted);
                SetTimer(hwnd, ghostTimerId, 400, NULL);

                InvalidateRect(hwnd, NULL, TRUE);
                UpdateWindow(hwnd);

                initializeCoins();
                generateCoins();

                generatePlayer();
                generateGhosts();

                HDC hdc = GetDC(hwnd);
                RedrawGameField(hdc, hwnd);
                DrawFullGameField(hdc, hwnd);
                DrawGameField(hdc, hwnd);
                ReleaseDC(hwnd, hdc);
            } else if (LOWORD(wParam) == 2) {
                PostMessage(hwnd, WM_CLOSE, 0, 0);
            } else if (LOWORD(wParam) == 3) {
                MessageBox(NULL, 
                    L"Pac-Man Game Rules:\n\n"
                    L"- Goal: Collect all coins on the game field controlled by ghosts.\n\n"
                    L"- Control Pac-Man using WASD keys to move around.\n\n"
                    L"- Pac-Man can collect coins, earning points for each.\n\n"
                    L"- Avoid ghosts chasing Pac-Man. Collision ends the game.\n\n"
                    L"- Use quick reflexes and strategic movement to win!\n\n"
                    L"Good luck!", 
                    L"About Pac-Man", MB_OK);
            }
            break;
        }

        case WM_TIMER: {
            if (wParam == ghostTimerId) {
                moveGhosts();
                HDC hdc = GetDC(hwnd);
                DrawGameField(hdc, hwnd);
                ReleaseDC(hwnd, hdc);
            }
            break;
        }

        case WM_KEYDOWN: {
            int prevPlayerX = playerX;
            int prevPlayerY = playerY;

            switch (wParam) {
                case 'W':
                    if (playerY > 0 && gameField[playerY - 1][playerX] != 1) {
                        playerY--;
                        if (playerY < 10) {
                            GenerateNewRow(playerY++);
                        }
                    }
                    break;
                case 'S':
                    if (playerY < OY - 1 && gameField[playerY + 1][playerX] != 1) {
                        playerY++;
                    }
                    break;
                case 'A':
                    if (playerX > 0 && gameField[playerY][playerX - 1] != 1) {
                        playerX--;
                    }
                    break;
                case 'D':
                    if (playerX < OX - 1 && gameField[playerY][playerX + 1] != 1) {
                        playerX++;
                    }
                    break;
            }

            HDC hdc = GetDC(hwnd);
            DrawGameField(hdc, hwnd);
            ReleaseDC(hwnd, hdc);
            break;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawFullGameField(hdc, hwnd);
            DrawGameField(hdc, hwnd);
            if (k == 0 || distance == 0) {
                RedrawGameField(hdc, hwnd);
            }
            wchar_t coinCountText[50];
            swprintf(coinCountText, 50, L"Total Score: %d", score);
            TextOut(hdc, 2300, 10, coinCountText, wcslen(coinCountText));
            EndPaint(hdc, &ps);
            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)(COLOR_BACKGROUND);
    wc.lpszClassName = L"WindowClass";
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(0,
        L"WindowClass",
        L"Pacman.exe",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1080, 720,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
