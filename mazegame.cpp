#include <iostream>
#include <vector>
#include <cstdlib>
#include <cctype>
using namespace std;

const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string CYAN   = "\033[36m";
const string RESET  = "\033[0m";
const string PINK = "\033[95m";

const string PLAYER = "☃";
const string WALL   = "██";
const string EXIT   = "🚪";
const string PATH   = "  ";

void clearScreen() { system("clear");}
void playSound(string sound) {
    system(("afplay /System/Library/Sounds/" + sound +
            " >/dev/null 2>&1 &").c_str());
}

void drawMaze(const vector<vector<char>> &maze, int px, int py){
    cout << CYAN;
    cout << "===================================\n";
    cout << "         ☃ MAZE ESCAPE ☃          \n";
    cout << "===================================\n";
    cout << RESET << "\n";
    for(int i = 0; i < maze.size(); i++) {
        for(int j = 0; j < maze[0].size(); j++) {
            if (i == px && j == py) {
                cout << PINK << PLAYER << ' ' << RESET;
            } else if (maze[i][j] == '#') {
                cout << GREEN << WALL << RESET;
            }
            else if (maze[i][j] == 'E') {
                cout << EXIT << ' ';
            }
            else {
                cout << PATH;
            }
        }
        cout << '\n';
    }
}

int main() {
    vector<vector<char>> maze = {
        {'#','#','#','#','#','#','#','#','#','#','#','#'},
        {'#','S','.','.','.','#','.','.','.','.','.','#'},
        {'#','.','#','#','.','#','.','#','#','#','.','#'},
        {'#','.','#','.','.','.','.','.','.','#','.','#'},
        {'#','.','#','.','#','#','#','#','.','#','.','#'},
        {'#','.','.','.','#','.','.','#','.','.','.','#'},
        {'#','#','#','.','#','.','#','#','#','#','.','#'},
        {'#','.','.','.','.','.','#','.','.','.','.','#'},
        {'#','.','#','#','#','.','#','.','#','#','.','#'},
        {'#','.','.','.','#','.','.','.','#','.','.','#'},
        {'#','.','#','.','.','#','#','.','.','.','E','#'},
        {'#','#','#','#','#','#','#','#','#','#','#','#'}
    };

    // Starting position (S)
    int px = 1;
    int py = 1;
    int moves = 0;
    while (true) {
        clearScreen();
        drawMaze(maze, px, py);
        cout << "\n";
        cout << CYAN << "Moves: " << moves << RESET << "\n\n";
        cout << "Controls:\n";
        cout << "  W - Move Up\n";
        cout << "  S - Move Down\n";
        cout << "  A - Move Left\n";
        cout << "  D - Move Right\n";
        cout << "  Q - Quit Game\n\n";
        cout << "Enter move: ";
        char c; cin >> c;
        c = tolower(c);
        if (c == 'q'){
            playSound("Basso.aiff");
            clearScreen();
            cout << CYAN;
            cout << "===================================\n";
            cout << "     Thanks for Playing! ☃\n";
            cout << "===================================\n";
            cout << RESET;
            cout << "\nTotal Moves: " << moves << "\n";
            break;
        }

        int nx = px;
        int ny = py;
        if (c == 'w') nx--;
        else if (c == 's') nx++;
        else if (c == 'a') ny--;
        else if (c == 'd') ny++;
        else continue;

        // Check if move is valid
        if (maze[nx][ny] != '#') {
            px = nx;
            py = ny;
            moves++;
            playSound("Tink.aiff");
        }

        // Check if player reached exit
        if (maze[px][py] == 'E') {
            clearScreen();
            drawMaze(maze, px, py);
            cout << "\n";
            cout << CYAN;
            cout << "===================================\n";
            cout << "     🎉 CONGRATULATIONS! 🎉\n";
            cout << "      The Snowman Escaped!\n";
            cout << "===================================\n";
            cout << RESET;
            playSound("Hero.aiff");
            cout << "\nTotal Moves: " << moves << "\n";
            break;
        }
    }
    return 0;
}