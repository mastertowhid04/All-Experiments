#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define WIDTH 42   // updated board width
#define HEIGHT 22  // updated board height
#define MAX_SNAKE 800
#define FRUITS_PER_WALL_PASS 5

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum Direction dir;

int gameOver;
int score;
int fruitX, fruitY;
int bigFruitX, bigFruitY;
int tailX[MAX_SNAKE], tailY[MAX_SNAKE];
int nTail;

int x, y;
int wallPassActive = 0;
int fruitsSinceWallPass = 0;

// Function declarations
void Setup();
void Draw();
void Input();
void Logic();

// Initialize game
void Setup() {
    gameOver = 0;
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    score = 0;
    nTail = 0;
    wallPassActive = 0;
    fruitsSinceWallPass = 0;

    srand(time(0));
    fruitX = rand() % (WIDTH - 2) + 1;
    fruitY = rand() % HEIGHT;
    bigFruitX = rand() % (WIDTH - 2) + 1;
    bigFruitY = rand() % HEIGHT;
}

// Draw the board
void Draw() {
    system("cls");

    // Top wall
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    // Board content
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1) {
                printf("#"); // side walls
                continue;
            }

            if (i == y && j == x)
                printf("O"); // snake head
            else if (i == fruitY && j == fruitX)
                printf("F"); // regular fruit
            else if (score >= 100 && i == bigFruitY && j == bigFruitX)
                printf("B"); // big fruit
            else {
                int print = 0;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o"); // tail
                        print = 1;
                    }
                }
                if (!print) printf(" ");
            }
        }
        printf("\n");
    }

    // Bottom wall
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    // Score and power-up info
    printf("Score: %d\n", score);
    printf("Pass Through Walls: %s\n", wallPassActive ? "YES" : "NO");
    if (!wallPassActive && score >= 50)
        printf("Press SPACE to enable Pass Through Walls (lasts 5 fruits)\n");
}

// Input handling
void Input() {
    if (_kbhit()) {
        char ch = _getch();
        switch (ch) {
            case 'a': if (dir != RIGHT) dir = LEFT; break;
            case 'd': if (dir != LEFT) dir = RIGHT; break;
            case 'w': if (dir != DOWN) dir = UP; break;
            case 's': if (dir != UP) dir = DOWN; break;
            case 'x': gameOver = 1; break; // exit
            case ' ':
                if (score >= 50 && !wallPassActive) {
                    wallPassActive = 1;
                    fruitsSinceWallPass = 0;
                }
                break;
        }
    }
}

// Game logic
void Logic() {
    int prevX = tailX[0], prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
    }

    // Pass Through Walls wrap-around
    if (wallPassActive) {
        if (x <= 0) x = WIDTH - 2;
        else if (x >= WIDTH - 1) x = 1;
        if (y < 0) y = HEIGHT - 1;
        else if (y >= HEIGHT) y = 0;

        if (fruitsSinceWallPass >= FRUITS_PER_WALL_PASS)
            wallPassActive = 0; // pass through ends
    } else {
        if (x <= 0 || x >= WIDTH - 1 || y < 0 || y >= HEIGHT)
            gameOver = 1; // normal wall collision
    }

    // Tail collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = 1;
    }

    // Fruit eaten
    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % (WIDTH - 2) + 1;
        fruitY = rand() % HEIGHT;
        nTail++;
        if (wallPassActive) fruitsSinceWallPass++;
    }

    // Big fruit
    if (score >= 100 && x == bigFruitX && y == bigFruitY) {
        score += 50;
        gameOver = 1;
    }
}

int main() {
    char choice;
    do {
        Setup();
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(80);
        }
        printf("Game Over! Final Score: %d\n", score);
        printf("Press R to restart or any other key to exit.\n");
        choice = _getch();
    } while (choice == 'r' || choice == 'R');

    return 0;
}


