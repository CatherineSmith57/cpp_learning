/*
Russian Blocks (Tetris) - terminal version in C++
Single-file implementation that works on Unix-like systems and Windows.

Controls:
 - a / Left Arrow  : move left
 - d / Right Arrow : move right
 - s / Down Arrow  : soft drop
 - w / Up Arrow    : rotate clockwise
 - space           : hard drop
 - p               : pause
 - q               : quit

Build (Linux/macOS):
  g++ -std=c++17 -O2 main.cpp -o rblocks -pthread

Build (Windows with MSYS/MinGW):
  g++ -std=c++17 -O2 main.cpp -o rblocks.exe

Notes:
 - Terminal must support ANSI escapes (most do).
 - On Unix the program will set terminal to raw mode while running and restores it on exit.
*/

#include <bits/stdc++.h>
using namespace std;

#ifdef _WIN32
  #include <conio.h>
  #include <windows.h>
#else
  #include <termios.h>
  #include <unistd.h>
  #include <sys/select.h>
#endif

// Game constants
const int BOARD_W = 10;
const int BOARD_H = 20;
const char BLOCK_CHAR = '█';
const char EMPTY_CHAR = ' ';

// Key codes abstraction
enum Key {
    K_NONE,
    K_LEFT,
    K_RIGHT,
    K_DOWN,
    K_ROTATE,
    K_DROP,
    K_QUIT,
    K_PAUSE
};

// Tetromino definitions: 7 pieces, each with up to 4 rotation states
// Each state is 4 (x,y) coordinates relative to the piece origin
using Cells = array<pair<int,int>,4>;
using Rotations = vector<Cells>;

struct Piece {
    vector<Cells> rotations;
    int color; // placeholder, could be used for colored output
};

vector<Piece> make_pieces() {
    vector<Piece> pieces;
    // I - cyan
    pieces.push_back({{
        Cells{{ {0,1},{1,1},{2,1},{3,1} }},
        Cells{{ {2,0},{2,1},{2,2},{2,3} }}
    } , 6});
    // O - yellow
    pieces.push_back({{
        Cells{{ {1,0},{2,0},{1,1},{2,1} }}
    } , 3});
    // T - purple
    pieces.push_back({{
        Cells{{ {1,0},{0,1},{1,1},{2,1} }},
        Cells{{ {1,0},{1,1},{2,1},{1,2} }},
        Cells{{ {0,1},{1,1},{2,1},{1,2} }},
        Cells{{ {1,0},{0,1},{1,1},{1,2} }}
    } , 5});
    // S - green
    pieces.push_back({{
        Cells{{ {1,0},{2,0},{0,1},{1,1} }},
        Cells{{ {1,0},{1,1},{2,1},{2,2} }}
    } , 2});
    // Z - red
    pieces.push_back({{
        Cells{{ {0,0},{1,0},{1,1},{2,1} }},
        Cells{{ {2,0},{1,1},{2,1},{1,2} }}
    } , 1});
    // J - blue
    pieces.push_back({{
        Cells{{ {0,0},{0,1},{1,1},{2,1} }},
        Cells{{ {1,0},{2,0},{1,1},{1,2} }},
        Cells{{ {0,1},{1,1},{2,1},{2,2} }},
        Cells{{ {1,0},{1,1},{0,2},{1,2} }}
    } , 4});
    // L - orange
    pieces.push_back({{
        Cells{{ {2,0},{0,1},{1,1},{2,1} }},
        Cells{{ {1,0},{1,1},{1,2},{2,2} }},
        Cells{{ {0,1},{1,1},{2,1},{0,2} }},
        Cells{{ {0,0},{1,0},{1,1},{1,2} }}
    } , 208});
    return pieces;
}

// Terminal utilities (raw mode, non-blocking input)
#ifndef _WIN32
struct TermiosGuard {
    struct termios oldt;
    bool enabled;
    TermiosGuard(): enabled(false) {}
    void enable_raw() {
        if (tcgetattr(STDIN_FILENO, &oldt) == -1) return;
        struct termios raw = oldt;
        raw.c_lflag &= ~(ECHO | ICANON | ISIG);
        raw.c_iflag &= ~(IXON | ICRNL);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
        enabled = true;
    }
    void restore() {
        if (enabled) tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
        enabled = false;
    }
    ~TermiosGuard() { restore(); }
};
#endif

// Non-blocking key read
Key read_key() {
#ifdef _WIN32
    if (!_kbhit()) return K_NONE;
    int c = _getch();
    if (c == 0 || c == 224) { // arrow keys
        int c2 = _getch();
        if (c2 == 75) return K_LEFT;
        if (c2 == 77) return K_RIGHT;
        if (c2 == 80) return K_DOWN;
        if (c2 == 72) return K_ROTATE;
        return K_NONE;
    } else {
        if (c == 'a' || c == 'A') return K_LEFT;
        if (c == 'd' || c == 'D') return K_RIGHT;
        if (c == 's' || c == 'S') return K_DOWN;
        if (c == 'w' || c == 'W') return K_ROTATE;
        if (c == ' ') return K_DROP;
        if (c == 'q' || c == 'Q') return K_QUIT;
        if (c == 'p' || c == 'P') return K_PAUSE;
        return K_NONE;
    }
#else
    // use select to see if input is available
    fd_set set;
    struct timeval tv;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    int rv = select(STDIN_FILENO+1, &set, NULL, NULL, &tv);
    if (rv > 0) {
        char c;
        if (read(STDIN_FILENO, &c, 1) <= 0) return K_NONE;
        if (c == '\033') { // escape sequence, possibly arrow
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) <= 0) return K_NONE;
            if (read(STDIN_FILENO, &seq[1], 1) <= 0) return K_NONE;
            if (seq[0] == '[') {
                if (seq[1] == 'A') return K_ROTATE; // up
                if (seq[1] == 'B') return K_DOWN;   // down
                if (seq[1] == 'C') return K_RIGHT;  // right
                if (seq[1] == 'D') return K_LEFT;   // left
            }
            return K_NONE;
        } else {
            if (c == 'a' || c == 'A') return K_LEFT;
            if (c == 'd' || c == 'D') return K_RIGHT;
            if (c == 's' || c == 'S') return K_DOWN;
            if (c == 'w' || c == 'W') return K_ROTATE;
            if (c == ' ') return K_DROP;
            if (c == 'q' || c == 'Q') return K_QUIT;
            if (c == 'p' || c == 'P') return K_PAUSE;
            return K_NONE;
        }
    }
    return K_NONE;
#endif
}

// Helper to clear screen and move cursor to home
void clear_screen() {
    cout << "\033[H\033[J";
}

// Draw the board and UI
void draw(const vector<int>& board, int w, int h, const vector<pair<int,int>>& ghostCells,
          const vector<pair<int,int>>& pieceCells, int score, int level, const vector<int>& nextPieceGrid) {
    // top info
    cout << "\033[H"; // move cursor to home
    cout << "Russian Blocks (Tetris) - Score: " << score << "  Level: " << level << "\n";
    // left padding to center a little
    for (int y = 0; y < h; ++y) {
        cout << "|";
        for (int x = 0; x < w; ++x) {
            int v = board[y * w + x];
            bool drawn = false;
            // check pieceCells (current falling piece)
            for (auto &c : pieceCells) {
                if (c.first == x && c.second == y) {
                    cout << BLOCK_CHAR;
                    drawn = true;
                    break;
                }
            }
            if (drawn) continue;
            // check ghost
            for (auto &c : ghostCells) {
                if (c.first == x && c.second == y) {
                    cout << ".";
                    drawn = true;
                    break;
                }
            }
            if (drawn) continue;

            if (v) cout << BLOCK_CHAR;
            else cout << EMPTY_CHAR;
        }
        cout << "|\n";
    }
    // bottom border
    cout << "+"; for (int i=0;i<w;i++) cout << "-"; cout << "+\n";
    // Next piece small grid (3x4)
    cout << "Next:\n";
    int nxw = 4, nxh = 4;
    for (int y = 0; y < nxh; ++y) {
        for (int x = 0; x < nxw; ++x) {
            int idx = y*nxw + x;
            if (idx < (int)nextPieceGrid.size() && nextPieceGrid[idx]) cout << BLOCK_CHAR;
            else cout << EMPTY_CHAR;
        }
        cout << "\n";
    }
    cout << "Controls: A/D = left/right, S = down, W/up = rotate, space = hard drop, P = pause, Q = quit\n";
    cout << flush;
}

// Check collision for a piece at (px,py) with given rotation cells
bool collides(const vector<int>& board, int w, int h, const Cells& cells, int px, int py) {
    for (auto &c : cells) {
        int x = px + c.first;
        int y = py + c.second;
        if (x < 0 || x >= w || y < 0 || y >= h) return true;
        if (board[y*w + x]) return true;
    }
    return false;
}

// Lock piece into board
void place_piece(vector<int>& board, int w, const Cells& cells, int px, int py) {
    for (auto &c : cells) {
        int x = px + c.first;
        int y = py + c.second;
        if (y >= 0 && y < (int)board.size()/w && x >= 0 && x < w) {
            board[y*w + x] = 1;
        }
    }
}

// Clear full lines, return number of lines cleared
int clear_lines(vector<int>& board, int w, int h) {
    int lines = 0;
    for (int y = h-1; y >= 0; --y) {
        bool full = true;
        for (int x = 0; x < w; ++x) {
            if (!board[y*w + x]) { full = false; break; }
        }
        if (full) {
            lines++;
            // move everything above down
            for (int ty = y; ty > 0; --ty) {
                for (int x = 0; x < w; ++x) {
                    board[ty*w + x] = board[(ty-1)*w + x];
                }
            }
            // clear top row
            for (int x = 0; x < w; ++x) board[0*w + x] = 0;
            y++; // recheck same row index since it now holds previous row
        }
    }
    return lines;
}

// Create a small 4x4 grid representing a rotation state's occupancy for preview
vector<int> make_next_preview(const Cells& cells) {
    vector<int> grid(16,0);
    for (auto &c : cells) {
        int x = c.first;
        int y = c.second;
        if (x>=0 && x<4 && y>=0 && y<4) grid[y*4 + x] = 1;
    }
    return grid;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    srand((unsigned)time(NULL));
    auto pieces = make_pieces();

#ifndef _WIN32
    TermiosGuard term;
    term.enable_raw();
#endif

    vector<int> board(BOARD_W * BOARD_H, 0);

    int score = 0;
    int level = 1;
    int linesClearedTotal = 0;
    bool gameOver = false;

    // RNG bag system for nicer randomization
    vector<int> bag;
    auto refill_bag = [&]() {
        bag.clear();
        for (int i=0;i<(int)pieces.size();++i) bag.push_back(i);
        // shuffle
        for (int i=bag.size()-1;i>0;--i) {
            int j = rand() % (i+1);
            swap(bag[i], bag[j]);
        }
    };

    refill_bag();

    auto next_piece_index = [&]() {
        if (bag.empty()) refill_bag();
        int idx = bag.back(); bag.pop_back(); return idx;
    };

    int currentIdx = next_piece_index();
    int nextIdx = next_piece_index();
    int rot = 0;
    int px = BOARD_W/2 - 2;
    int py = 0;

    // adjust spawn for some pieces to center better
    auto spawn_piece = [&](int idx, int &out_px, int &out_py, int &out_rot) {
        out_rot = 0;
        out_px = BOARD_W/2 - 2;
        out_py = 0;
        // For I piece, a little higher
        if (idx == 0) out_px = BOARD_W/2 - 2, out_py = -1;
        // O piece uses its 2x2 shape typical spawn position
        if (idx == 1) out_px = BOARD_W/2 - 2, out_py = 0;
    };

    spawn_piece(currentIdx, px, py, rot);

    using clk = chrono::steady_clock;
    auto lastTick = clk::now();

    double tick_seconds = 0.8; // initial fall speed (decreases as level increases)
    bool paused = false;

    auto compute_tick = [&](){
        // typical tetris speeds; simplified: faster each level
        double base = 0.8;
        double factor = pow(0.85, level-1);
        return max(0.05, base * factor);
    };

    tick_seconds = compute_tick();

    // Game loop
    while (!gameOver) {
        // Timing
        auto now = clk::now();
        double elapsed = chrono::duration<double>(now - lastTick).count();

        // Input handling (non-blocking)
        Key k = read_key();
        while (k != K_NONE) {
            if (k == K_QUIT) { gameOver = true; break; }
            if (k == K_PAUSE) { paused = !paused; }
            if (!paused) {
                if (k == K_LEFT) {
                    if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px-1, py))
                        px--;
                } else if (k == K_RIGHT) {
                    if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px+1, py))
                        px++;
                } else if (k == K_DOWN) {
                    if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, py+1))
                        py++;
                } else if (k == K_ROTATE) {
                    int nextRot = (rot + 1) % pieces[currentIdx].rotations.size();
                    if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[nextRot], px, py)) {
                        rot = nextRot;
                    } else {
                        // simple wall kick attempts
                        if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[nextRot], px-1, py)) {
                            px--; rot = nextRot;
                        } else if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[nextRot], px+1, py)) {
                            px++; rot = nextRot;
                        }
                    }
                } else if (k == K_DROP) {
                    // hard drop
                    while (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, py+1)) {
                        py++;
                    }
                    place_piece(board, BOARD_W, pieces[currentIdx].rotations[rot], px, py);
                    int gained = clear_lines(board, BOARD_W, BOARD_H);
                    if (gained > 0) {
                        // scoring: classic-ish: 1->40,2->100,3->300,4->1200 times level
                        static int scoreTable[5] = {0,40,100,300,1200};
                        score += scoreTable[gained] * level;
                        linesClearedTotal += gained;
                        level = 1 + linesClearedTotal / 10;
                        tick_seconds = compute_tick();
                    }
                    // spawn next
                    currentIdx = nextIdx;
                    nextIdx = next_piece_index();
                    spawn_piece(currentIdx, px, py, rot);
                    // check if spawned collides => game over
                    if (collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, py)) {
                        gameOver = true;
                    }
                }
            }
            k = read_key();
        }

        if (paused) {
            // draw paused screen
            vector<pair<int,int>> pcells;
            draw(board, BOARD_W, BOARD_H, {}, pcells, score, level, make_next_preview(pieces[nextIdx].rotations[0]));
            cout << "\n-- PAUSED -- Press P to resume\n";
            this_thread::sleep_for(chrono::milliseconds(50));
            continue;
        }

        // Automatic drop
        if (elapsed >= tick_seconds) {
            lastTick = now;
            // try to move piece down
            if (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, py+1)) {
                py++;
            } else {
                // lock it
                place_piece(board, BOARD_W, pieces[currentIdx].rotations[rot], px, py);
                int gained = clear_lines(board, BOARD_W, BOARD_H);
                if (gained > 0) {
                    static int scoreTable[5] = {0,40,100,300,1200};
                    score += scoreTable[gained] * level;
                    linesClearedTotal += gained;
                    level = 1 + linesClearedTotal / 10;
                    tick_seconds = compute_tick();
                }
                // spawn next
                currentIdx = nextIdx;
                nextIdx = next_piece_index();
                spawn_piece(currentIdx, px, py, rot);
                // check game over
                if (collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, py)) {
                    gameOver = true;
                }
            }
        }

        // Prepare cells for drawing current piece and ghost
        vector<pair<int,int>> pieceCells;
        for (auto &c : pieces[currentIdx].rotations[rot]) {
            int x = px + c.first;
            int y = py + c.second;
            pieceCells.push_back({x,y});
        }

        // compute ghost (where piece would land)
        int gpy = py;
        while (!collides(board, BOARD_W, BOARD_H, pieces[currentIdx].rotations[rot], px, gpy+1)) gpy++;
        vector<pair<int,int>> ghostCells;
        for (auto &c : pieces[currentIdx].rotations[rot]) {
            int x = px + c.first;
            int y = gpy + c.second;
            ghostCells.push_back({x,y});
        }

        auto nextPreview = make_next_preview(pieces[nextIdx].rotations[0]);

        // Draw
        draw(board, BOARD_W, BOARD_H, ghostCells, pieceCells, score, level, nextPreview);

        // small sleep to avoid busy spin
        this_thread::sleep_for(chrono::milliseconds(10));
    }

    // final screen
    clear_screen();
    cout << "Game Over! Final Score: " << score << "\n";
    cout << "Lines cleared: " << linesClearedTotal << " Level: " << level << "\n";
    cout << "Thanks for playing.\n";

#ifndef _WIN32
    // term destructor will restore
#endif
    return 0;
}