#include <iostream>    
#include <conio.h>      
#include <windows.h>    
using namespace std;

const int ROWS = 21;
const int COLS = 19;
const int GHOSTS = 3;
const char originalMap[ROWS][COLS + 1] = {
    "###################",
    "#o.......#.......o#",
    "#.##.###.#.###.##.#",
    "#.................#",
    "#.##.#.#####.#.##.#",
    "#....#...#...#....#",
    "####.###.#.###.####",
    "####.#.......#.####",
    "####.#.##.##.#.####",
    "#........#........#",
    "####.#.#####.#.####",
    "####.#.......#.####",
    "####.#.#####.#.####",
    "#........#........#",
    "#.##.###.#.###.##.#",
    "#o.#..... .....#.o#",
    "##.#.#.#####.#.#.##",
    "#....#...#...#....#",
    "#.######.#.######.#",
    "#.................#",
    "###################"
};
// Part 2: Rehan
char gameMap[ROWS][COLS];
int pacRow;
int pacCol;
char direction; // current direction: w a s d
char wantedDirection; // last key pressed by the player
int ghostRow[GHOSTS];
int ghostCol[GHOSTS];
char ghostDir[GHOSTS];
bool ghostScared[GHOSTS];
int score;
int lives;
int dotsLeft;
int powerTime; 
int seed;
bool quitGame;

int randomNumber(int limit)
{
 seed = (seed * 25173 + 13849) % 65536;
 return (seed / 16) % limit;
}
void setColor(int color)
{
 SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void cursorToTop()
{
 COORD position = { 0, 0 };
 SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}
void clearScreen()
{
 cursorToTop();
 for (int i = 0; i < 35; i++)
 {
 cout << " \n";
 }
 cursorToTop();
}
// Part 3: Ibrahim 
void loadMap()
{
 dotsLeft = 0;
 for (int r = 0; r < ROWS; r++)
 {
 for (int c = 0; c < COLS; c++)
 {
 gameMap[r][c] = originalMap[r][c];
 if (gameMap[r][c] == '.' || gameMap[r][c] == 'o')
 {
 dotsLeft++;
 }
 }
 }
}

void resetGhost(int i)
{
 ghostRow[i] = 7;
 ghostCol[i] = 7 + i * 2; // columns 7, 9 and 11
 ghostDir[i] = 'a';
 ghostScared[i] = false;
}
void resetPositions()
{
 pacRow = 15;
 pacCol = 9;
 direction = 'a';
 wantedDirection = 'a';
 powerTime = 0;
 for (int i = 0; i < GHOSTS; i++)
 {
 resetGhost(i);
 }
}
// Part 4: Rahman 
int ghostAt(int r, int c)
{
    for (int i = 0; i < GHOSTS; i++)
    {
        if (ghostRow[i] == r && ghostCol[i] == c)
        {
            return i;
        }
    }
    return -1;
}
void drawGhost(int i)
{
    if (ghostScared[i])
    {
        setColor(9);
        cout << "W ";
    }
    else
    {
        setColor(11 + i);
        cout << "M ";
    }
}
void drawGame()
{
    cursorToTop();
    setColor(15);
    cout << "Score: " << score << "   Lives: " << lives << "      \n\n";
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            int g = ghostAt(r, c);
            if (g != -1)
            {
                drawGhost(g);
            }
            else if (r == pacRow && c == pacCol)
            {
                setColor(14);
                cout << "C ";
            }
            else if (gameMap[r][c] == '#')
            {
                setColor(9);
                cout << "# ";
            }
            else
            {
                setColor(15);
                cout << gameMap[r][c] << " ";
            }
        }
        cout << "\n";
    }
    setColor(7);
    cout << "\nW A S D: Move   P: Pause   Q: Quit\n";
}
// Part 5: Rehan
void readInput()
{
 if (_kbhit()) 
 {
 char key = _getch();
 if (key == 'w' || key == 'a' || key == 's' || key == 'd')
 {
 wantedDirection = key;
 }
 else if (key == 'q')
 {
 quitGame = true;
 }
 else if (key == 'p')
 {
 _getch(); 
 }
 }
}
// MOVEMENT
int nextRow(int r, char dir)
{
 if (dir == 'w') return r - 1;
 if (dir == 's') return r + 1;
 return r;
}

int nextCol(int c, char dir)
{
 if (dir == 'a') return c - 1;
 if (dir == 'd') return c + 1;
 return c;
}

bool canMove(int r, int c, char dir)
{
 return gameMap[nextRow(r, dir)][nextCol(c, dir)] != '#';
}
// Part 6: Ibrahim 
void eatDot()
{
 if (gameMap[pacRow][pacCol] == '.')
 {
 score = score + 10;
 dotsLeft--;
 }
 else if (gameMap[pacRow][pacCol] == 'o')
 {
 score = score + 50;
 dotsLeft--;
 powerTime = 40;
 for (int i = 0; i < GHOSTS; i++)
 {
 ghostScared[i] = true;
 }
 }
 gameMap[pacRow][pacCol] = ' ';
}
void movePacman()
{
 if (canMove(pacRow, pacCol, wantedDirection))
 {
 direction = wantedDirection;
 }
 if (canMove(pacRow, pacCol, direction))
 {
 pacRow = nextRow(pacRow, direction);
 pacCol = nextCol(pacCol, direction);
 eatDot();
 }
}
// Part 7: Rahman 
char chaseDirection(int i)
{
    if (pacRow < ghostRow[i] && canMove(ghostRow[i], ghostCol[i], 'w'))
        return 'w';
    if (pacRow > ghostRow[i] && canMove(ghostRow[i], ghostCol[i], 's'))
        return 's';
    if (pacCol < ghostCol[i] && canMove(ghostRow[i], ghostCol[i], 'a'))
        return 'a';
    if (pacCol > ghostCol[i] && canMove(ghostRow[i], ghostCol[i], 'd'))
        return 'd';
    return ghostDir[i];
}
void moveGhosts()
{
    char allDirections[4] = { 'w', 'a', 's', 'd' };
    for (int i = 0; i < GHOSTS; i++)
    {
        int chance = randomNumber(10);
        if (chance < 4 && !ghostScared[i])
        {
            ghostDir[i] = chaseDirection(i);     
        }
        else if (chance > 7)
        {
            ghostDir[i] = allDirections[randomNumber(4)];   
        }
        while (!canMove(ghostRow[i], ghostCol[i], ghostDir[i]))
        {
            ghostDir[i] = allDirections[randomNumber(4)];
        }
        if (!ghostScared[i] || powerTime % 2 == 0)
        {
            ghostRow[i] = nextRow(ghostRow[i], ghostDir[i]);
            ghostCol[i] = nextCol(ghostCol[i], ghostDir[i]);
        }
    }
}

// Part 8: Rehan 
void checkCollision()
{
 for (int i = 0; i < GHOSTS; i++)
 {
 if (ghostRow[i] == pacRow && ghostCol[i] == pacCol)
 {
 if (ghostScared[i])
 {
 score = score + 200;
 resetGhost(i);
 }
 else
 {
 lives--;
 drawGame();
 Sleep(1000);
 resetPositions();
 }
 }
 }
}
// Counts down power mode
void updatePower()
{
 if (powerTime > 0)
 {
 powerTime--;
 if (powerTime == 0)
 {
 for (int i = 0; i < GHOSTS; i++)
 {
 ghostScared[i] = false;
 }
 }
 }
}
// Part 9: Ibrahim 
// MAIN GAME 
void playGame()
{
 score = 0;
 lives = 3;
 quitGame = false;
 loadMap();
 resetPositions();
 clearScreen();
 while (lives > 0 && dotsLeft > 0 && !quitGame)
 {
 readInput();
 movePacman();
 checkCollision();
 moveGhosts();
 checkCollision();
 updatePower();
 drawGame();
 Sleep(200); 
 }
 clearScreen();
 setColor(14);
 if (dotsLeft == 0)
 cout << "YOU WIN!\n";
 else
 cout << "GAME OVER\n";
 cout << "Your score: " << score << "\n";
}
// Part 10: Rahman 
int main()
{
    seed = GetTickCount() % 65536;   
    char choice = 'y';
    clearScreen();
    setColor(14);
    cout << "===== PAC-MAN =====\n\n";
    setColor(15);
    cout << "C = You        M = Ghost      W = Scared ghost\n";
    cout << ". = 10 points  o = Power pellet (eat ghosts)\n\n";
    cout << "Press any key to start...";
    _getch();
    while (choice == 'y')
    {
        playGame();
        cout << "\nPlay again? (y/n): ";
        choice = _getch();
    }
    setColor(7);
    return 0;
}
