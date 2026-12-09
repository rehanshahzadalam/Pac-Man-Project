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
// Part 2: Rehan will do this part (Variables and helper functions)
// ---------- GAME VARIABLES ----------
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
int powerTime; // how long power mode will last
int seed; // used to make random numbers
bool quitGame;
// ---------- HELPER FUNCTIONS ----------
// Gives a random number from 0 to limit - 1
int randomNumber(int limit)
{
 seed = (seed * 25173 + 13849) % 65536;
 return (seed / 16) % limit;
}
// Colors: 7 grey, 9 blue, 11 cyan, 12 red, 13 pink, 14 yellow, 15 white
void setColor(int color)
{
 SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
// Moves the cursor to the top left corner of the screen
void cursorToTop()
{
 COORD position = { 0, 0 };
 SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}
// Clears the screen by printing spaces over everything
void clearScreen()
{
 cursorToTop();
 for (int i = 0; i < 35; i++)
 {
 cout << " \n";
 }
 cursorToTop();
}
// Part 3: Ibrahim will do this part (Map loading and reset)
// ---------- SETUP FUNCTIONS ----------
// Copies the maze and counts the dots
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
// Sends one ghost to its starting place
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
// Part 4: Rahman will do this part (Drawing the game)
// ---------- DRAWING ---------
// Returns the ghost number at this place, or -1 if no ghost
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
        // ghost 0 is cyan, ghost 1 is red, ghost 2 is pink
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
// Part 5: Rehan will do this part (Keyboard input and direction checks)
// ---------- INPUT ----------
void readInput()
{
 if (_kbhit()) // true if a key was pressed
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
 _getch(); // wait until any key is pressed
 }
 }
}
// ---------- MOVEMENT ----------
// Finds the next row in the given direction
int nextRow(int r, char dir)
{
 if (dir == 'w') return r - 1;
 if (dir == 's') return r + 1;
 return r;
}
// Finds the next column in the given direction
int nextCol(int c, char dir)
{
 if (dir == 'a') return c - 1;
 if (dir == 'd') return c + 1;
 return c;
}
// True if there is no wall in that direction
bool canMove(int r, int c, char dir)
{
 return gameMap[nextRow(r, dir)][nextCol(c, dir)] != '#';
}
// Part 6: Ibrahim will do this part (Pac-Man eating and moving)
// Pac-Man eats whatever is on his square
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
 // Turn only if the new direction is open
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
// Part 7: Rahman will do this part (Ghost movement)
// Direction that leads towards Pac-Man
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
            ghostDir[i] = chaseDirection(i);      // follow Pac-Man
        }
        else if (chance > 7)
        {
            ghostDir[i] = allDirections[randomNumber(4)];   // random turn
        }
        // If there is a wall, pick another direction
        while (!canMove(ghostRow[i], ghostCol[i], ghostDir[i]))
        {
            ghostDir[i] = allDirections[randomNumber(4)];
        }
        // Scared ghosts are slower (they move every second turn)
        if (!ghostScared[i] || powerTime % 2 == 0)
        {
            ghostRow[i] = nextRow(ghostRow[i], ghostDir[i]);
            ghostCol[i] = nextCol(ghostCol[i], ghostDir[i]);
        }
    }
}

// Part 8: Rehan will do this part (Collision and power mode)
// Checks if Pac-Man and a ghost are on the same square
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
// Part 9: Ibrahim will do this part (Main game loop)
// ---------- MAIN GAME ----------
void playGame()
{
 score = 0;
 lives = 3;
 quitGame = false;
 loadMap();
 resetPositions();
 clearScreen();
 // The game loop runs again and again until the game ends
 while (lives > 0 && dotsLeft > 0 && !quitGame)
 {
 readInput();
 movePacman();
 checkCollision();
 moveGhosts();
 checkCollision();
 updatePower();
 drawGame();
 Sleep(200); // controls the speed of the game
 }
 clearScreen();
 setColor(14);
 if (dotsLeft == 0)
 cout << "YOU WIN!\n";
 else
 cout << "GAME OVER\n";
 cout << "Your score: " << score << "\n";
}
// Part 10: Rahman will do this part (Main function)
int main()
{
}
    seed = GetTickCount() % 65536;   // different game every time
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
    return 0
