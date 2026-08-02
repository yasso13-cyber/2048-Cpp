#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>

#if defined(_WIN32) || defined(_WIN64)
    #include <conio.h>
#else
    #include <unistd.h>
    #include <termios.h>
#endif

using namespace std;

const int SIZE = 4;
int board[SIZE][SIZE];
int score = 0;

// Platform-independent keyboard input handler
char getKeyPress() {
#if defined(_WIN32) || defined(_WIN64)
    char ch = _getch();
    if (ch == 'w' || ch == 'W') return 'W';
    if (ch == 's' || ch == 'S') return 'S';
    if (ch == 'a' || ch == 'A') return 'A';
    if (ch == 'd' || ch == 'D') return 'D';
    if (ch == 'x' || ch == 'X') return 'X';
    return ch;
#else
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSADOW, &old) < 0) perror("tcsetattr ~ICANON");
    if (buf == 'w' || buf == 'W') return 'W';
    if (buf == 's' || buf == 'S') return 'S';
    if (buf == 'a' || buf == 'A') return 'A';
    if (buf == 'd' || buf == 'D') return 'D';
    if (buf == 'x' || buf == 'X') return 'X';
    return buf;
#endif
}

// Spawns a 2 or a 4 randomly on an empty spot
void spawnTile() {
    vector<pair<int, int>> emptyCells;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                emptyCells.push_back({i, j});
            }
        }
    }
    if (!emptyCells.empty()) {
        int index = rand() % emptyCells.size();
        board[emptyCells[index].first][emptyCells[index].second] = (rand() % 10 == 0) ? 4 : 2;
    }
}

void initGame() {
    srand(time(0));
    score = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = 0;
        }
    }
    spawnTile();
    spawnTile();
}

void drawInterface() {
    // Clear the screen safely
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #else
        system("clear");
    #endif

    cout << "      --- 2048 GAME ---" << endl;
    cout << "      SCORE: " << score << "\n" << endl;

    for (int i = 0; i < SIZE; ++i) {
        cout << "-------------------------\n|";
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) {
                cout << "     |";
            } else {
                cout << setw(4) << board[i][j] << " |";
            }
        }
        cout << "\n";
    }
    cout << "-------------------------\n";
    cout << "W (Up) | A (Left) | S (Down) | D (Right) | X (Exit)\n";
}

// Rotates board 90 degrees clockwise to standardize movement logic
void rotateBoard() {
    int temp[SIZE][SIZE];
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            temp[j][SIZE - 1 - i] = board[i][j];
        }
    }
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = temp[i][j];
        }
    }
}

// Shifts and merges row blocks to the left
bool slideLeft() {
    bool moved = false;
    for (int i = 0; i < SIZE; ++i) {
        vector<int> row;
        // Collect non-zero values
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != 0) row.push_back(board[i][j]);
        }
        
        // Merge identical adjacent numbers
        vector<int> newRow;
        for (size_t j = 0; j < row.size(); ++j) {
            if (j + 1 < row.size() && row[j] == row[j + 1]) {
                newRow.push_back(row[j] * 2);
                score += row[j] * 2;
                moved = true;
                j++; // Skip merged element
            } else {
                newRow.push_back(row[j]);
            }
        }

        // Fill remaining spaces with zeros
        while (newRow.size() < SIZE) {
            newRow.push_back(0);
        }

        // Check if anything actually changed in the row layout
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != newRow[j]) moved = true;
            board[i][j] = newRow[j];
        }
    }
    return moved;
}

// Routes input directions by manipulating rotation mechanics
bool executeMove(char direction) {
    bool moved = false;
    if (direction == 'A') { // Left
        moved = slideLeft();
    } else if (direction == 'S') { // Down
        rotateBoard();
        moved = slideLeft();
        rotateBoard(); rotateBoard(); rotateBoard();
    } else if (direction == 'D') { // Right
        rotateBoard(); rotateBoard();
        moved = slideLeft();
        rotateBoard(); rotateBoard();
    } else if (direction == 'W') { // Up
        rotateBoard(); rotateBoard(); rotateBoard();
        moved = slideLeft();
        rotateBoard();
    }
    return moved;
}

// Checks if valid movement paths remain
bool isGameOver() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == 0) return false;
            if (i + 1 < SIZE && board[i][j] == board[i + 1][j]) return false;
            if (j + 1 < SIZE && board[i][j] == board[i][j + 1]) return false;
        }
    }
    return true;
}

int main() {
    initGame();
    while (true) {
        drawInterface();
        if (isGameOver()) {
            cout << "\nGame Over! Final score: " << score << endl;
            break;
        }

        char choice = getKeyPress();
        if (choice == 'X') {
            cout << "\nGame Exited. Safe travels!" << endl;
            break;
        }

        if (choice == 'W' || choice == 'A' || choice == 'S' || choice == 'D') {
            if (executeMove(choice)) {
                spawnTile();
            }
        }
    }
    return 0;
}