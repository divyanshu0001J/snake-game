#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define width 40
#define height 20

int x, y, foodX, foodY, points;
int game_over, best_score = 0;
int tailX[100], tailY[100];
int nTail;
int gameSpeed, baseSpeed;

enum eDirection
{
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
};
enum eDirection dir;

void HideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void ShowInstructions()
{
    system("cls");
    printf("========== SNAKE GAME INSTRUCTIONS ==========\n\n");
    printf("  CONTROLS:\n");
    printf("    W / Up Arrow    -> Move Up\n");
    printf("    S / Down Arrow  -> Move Down\n");
    printf("    A / Left Arrow  -> Move Left\n");
    printf("    D / Right Arrow -> Move Right\n");
    printf("    ESC             -> Exit game\n\n");
    printf("  RULES:\n");
    printf("    1. Eat 'F' to grow.\n");
    printf("    2. Hitting walls or yourself ends the game.\n\n");
    printf("  Press any key to choose difficulty...");
    _getch();
}

int DifficultyMenu()
{
    system("cls");
    printf("========== SELECT DIFFICULTY ==========\n\n");
    printf("1. Easy\n2. Medium\n3. Hard\n\nChoice: ");
    while (1)
    {
        if (_kbhit())
        {
            char choice = _getch();
            if (choice == '1')
                return 150;
            if (choice == '2')
                return 100;
            if (choice == '3')
                return 50;
        }
    }
}

void Setup()
{
    srand(time(NULL));
    game_over = 0;
    dir = STOP;
    x = width / 2;
    y = height / 2;

    foodX = (rand() % (width / 2 - 2) + 1) * 2;
    foodY = rand() % (height - 2) + 1;

    points = 0;
    nTail = 0;
    gameSpeed = baseSpeed;
}

void Draw()
{
    gotoxy(0, 0);
    for (int i = 0; i < width + 2; i++)
        printf("#");
    printf("\n");

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j <= width; j++)
        {
            if (j == 0 || j == width)
                printf("#");
            if (i == y && j == x)
                printf("O");
            else if (i == foodY && j == foodX)
                printf("F");
            else
            {
                int tailPrint = 0;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        printf("o");
                        tailPrint = 1;
                        break;
                    }
                }
                if (!tailPrint)
                    printf(" ");
            }
        }
        printf("\n");
    }
    for (int i = 0; i < width + 2; i++)
        printf("#");
    printf("\nScore: %d  | Best: %d | Speed: %dms  ", points, best_score, gameSpeed);
}

void Input()
{
    if (_kbhit())
    {
        int ch = _getch();
        if (ch == 0 || ch == 224)
        {
            ch = _getch();
            switch (ch)
            {
            case 72:
                if (dir != DOWN)
                    dir = UP;
                break;
            case 80:
                if (dir != UP)
                    dir = DOWN;
                break;
            case 75:
                if (dir != RIGHT)
                    dir = LEFT;
                break;
            case 77:
                if (dir != LEFT)
                    dir = RIGHT;
                break;
            }
        }
        else
        { // Normal keys
            switch (ch)
            {
            case 'w':
            case 'W':
                if (dir != DOWN)
                    dir = UP;
                break;
            case 's':
            case 'S':
                if (dir != UP)
                    dir = DOWN;
                break;
            case 'a':
            case 'A':
                if (dir != RIGHT)
                    dir = LEFT;
                break;
            case 'd':
            case 'D':
                if (dir != LEFT)
                    dir = RIGHT;
                break;
            case 27:
                game_over = 1;
                break;
            }
        }
    }
}

void Logic()
{
    int prevX = tailX[0], prevY = tailY[0], prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir)
    {
    case LEFT:
        x -= 2;
        break;
    case RIGHT:
        x += 2;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    default:
        break;
    }

    if (x < 0 || x >= width || y < 0 || y >= height)
        game_over = 1;
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            game_over = 1;

    if (x == foodX && y == foodY)
    {
        points += 10;
        nTail++;
        if (gameSpeed > 30)
            gameSpeed -= 5;
        foodX = (rand() % (width / 2 - 2) + 1) * 2;
        foodY = rand() % (height - 2) + 1;
    }
}

int main()
{
    HideCursor();
    ShowInstructions();
    while (1)

    {
        baseSpeed = DifficultyMenu();
        Setup();
        while (!game_over)
        {
            Draw();
            Input();
            Logic();
            Sleep(gameSpeed);
        }
        if (points > best_score)
            best_score = points;
        system("cls");
        printf("\nGAME OVER\nScore: %d | Best: %d\nPlay again? (y/n): ", points, best_score);
        char c = _getch();
        if (c != 'y' && c != 'Y')
            break;
    }
    return 0;
}
