// Sudoku Solver: backtracking + bitmasks + MRV (most-constrained cell first)
// Build: g++ -std=c++17 -O2 sudoku.cpp -o sudoku
// Usage: ./sudoku            -> solves built-in easy & hard puzzles
//        ./sudoku file.txt   -> 9 lines of 9 chars, '0' or '.' = empty
#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <chrono>

struct Sudoku {
    std::array<int, 81> g{};
    int row[9]{}, col[9]{}, box[9]{};   // bit d set => digit d used
    long long nodes = 0;

    static int boxOf(int r, int c) { return (r / 3) * 3 + c / 3; }

    bool load(const std::string& s) {   // 81 chars
        row[0]=row[1]=row[2]=row[3]=row[4]=row[5]=row[6]=row[7]=row[8]=0;
        for (int i = 0; i < 9; ++i) col[i] = box[i] = row[i] = 0;
        if (s.size() != 81) return false;
        for (int i = 0; i < 81; ++i) {
            char ch = s[i];
            int d = (ch >= '1' && ch <= '9') ? ch - '0' : 0;
            g[i] = 0;
            if (d) {
                int r = i / 9, c = i % 9, m = 1 << d;
                if ((row[r] | col[c] | box[boxOf(r, c)]) & m) return false; // invalid puzzle
                place(i, d);
            }
        }
        return true;
    }

    void place(int i, int d) {
        int r = i / 9, c = i % 9, m = 1 << d;
        g[i] = d; row[r] |= m; col[c] |= m; box[boxOf(r, c)] |= m;
    }
    void unplace(int i, int d) {
        int r = i / 9, c = i % 9, m = ~(1 << d);
        g[i] = 0; row[r] &= m; col[c] &= m; box[boxOf(r, c)] &= m;
    }

    bool solve() {
        ++nodes;
        int best = -1, bestMask = 0, bestCnt = 10;
        for (int i = 0; i < 81; ++i) {
            if (g[i]) continue;
            int r = i / 9, c = i % 9;
            int mask = ~(row[r] | col[c] | box[boxOf(r, c)]) & 0x3FE;
            int cnt = __builtin_popcount(mask);
            if (cnt == 0) return false;          // dead end
            if (cnt < bestCnt) { bestCnt = cnt; best = i; bestMask = mask; }
            if (cnt == 1) break;
        }
        if (best == -1) return true;             // solved
        for (int d = 1; d <= 9; ++d) {
            if (!(bestMask & (1 << d))) continue;
            place(best, d);
            if (solve()) return true;
            unplace(best, d);
        }
        return false;
    }

    void print() const {
        for (int r = 0; r < 9; ++r) {
            if (r % 3 == 0) std::cout << "+-------+-------+-------+\n";
            for (int c = 0; c < 9; ++c) {
                if (c % 3 == 0) std::cout << "| ";
                std::cout << (g[r * 9 + c] ? char('0' + g[r * 9 + c]) : '.') << ' ';
            }
            std::cout << "|\n";
        }
        std::cout << "+-------+-------+-------+\n";
    }
};

static void run(const std::string& name, const std::string& puzzle) {
    Sudoku s;
    std::cout << "\n--- " << name << " ---\n";
    if (!s.load(puzzle)) { std::cout << "Invalid puzzle.\n"; return; }
    s.print();
    auto t0 = std::chrono::steady_clock::now();
    bool ok = s.solve();
    double ms = std::chrono::duration<double, std::milli>(
                    std::chrono::steady_clock::now() - t0).count();
    if (ok) { std::cout << "Solved (" << s.nodes << " nodes, " << ms << " ms):\n"; s.print(); }
    else      std::cout << "No solution.\n";
}

int main(int argc, char** argv) {
    if (argc > 1) {
        std::ifstream in(argv[1]);
        if (!in) { std::cerr << "Cannot open " << argv[1] << "\n"; return 1; }
        std::string p, tok;
        while (in >> tok) for (char ch : tok) if (ch == '.' || (ch >= '0' && ch <= '9')) p += ch;
        run(argv[1], p);
        return 0;
    }
    run("Easy",
        "530070000600195000098000060800060003400803001700020006060000280000419005000080079");
    run("Hard (17 clues-style)",
        "000000010400000000020000000000050407008000300001090000300400200050100000000806000");
}
