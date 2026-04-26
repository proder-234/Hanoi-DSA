/*
 * Tower of Hanoi — DSA in C++
 *
 * Build: g++ -o hanoi hanoi.cpp
 *
 * DSA concepts:
 *   - Array-based stack (LIFO) for each peg
 *   - Recursive divide-and-conquer: T(n) = 2T(n-1) + 1 → O(2^n)
 *   - Iterative parity-based algorithm: same O(2^n), no recursion overhead
 */

#include <iostream>
#include <string>

using namespace std;

const int MAX_DISKS = 10;

const string COLORS[] = {
    "\033[91m", "\033[93m", "\033[92m", "\033[96m", "\033[94m",
    "\033[95m", "\033[33m", "\033[32m", "\033[36m", "\033[34m"
};
const string RESET = "\033[0m";
const string BOLD  = "\033[1m";
const string DIM   = "\033[2m";

// ── Array-based Stack ─────────────────────────────────────────────
// Each peg is a bounded stack: a fixed-size array with a top-of-stack
// index. Enforces descending order (larger disks always below smaller).

struct Stack {
    int arr[MAX_DISKS];
    int top;
    char label;

    void init(char l) { top = -1; label = l; }
    void push(int v)  { arr[++top] = v; }
    int  pop()        { return arr[top--]; }
    int  peek()       { return top >= 0 ? arr[top] : 9999; }
    bool empty()      { return top < 0; }
    int  size()       { return top + 1; }
    int  at(int i)    { return i <= top ? arr[i] : 0; }
};

// ── Game State ────────────────────────────────────────────────────

Stack pegs[3];
int num_disks   = 4;
int total_moves = 0;

void setup() {
    total_moves = 0;
    pegs[0].init('A');
    pegs[1].init('B');
    pegs[2].init('C');
    for (int i = num_disks; i >= 1; i--)
        pegs[0].push(i);
}

int optimal() { return (1 << num_disks) - 1; }

void pause() {
    cout << "\n  Press Enter to continue...";
    string tmp;
    getline(cin, tmp);
}

// ── Display ───────────────────────────────────────────────────────

void display() {
    cout << "\033[2J\033[H";
    int cw = 2 * num_disks + 3;

    cout << "\n" << BOLD << "  Tower of Hanoi" << RESET
         << DIM << "  |  " << num_disks << " disks  |  "
         << total_moves << " / " << optimal() << " moves" << RESET << "\n\n";

    for (int row = num_disks - 1; row >= 0; row--) {
        cout << "  ";
        for (int p = 0; p < 3; p++) {
            int d = pegs[p].at(row);
            if (d > 0) {
                int w   = 2 * d - 1;
                int pad = (cw - w) / 2;
                cout << string(pad, ' ')
                     << COLORS[(d - 1) % 10] << string(w, '=') << RESET
                     << string(pad, ' ');
            } else {
                int pad = cw / 2;
                cout << string(pad, ' ') << '|' << string(pad, ' ');
            }
        }
        cout << "\n";
    }

    cout << "  ";
    for (int p = 0; p < 3; p++) cout << string(cw, '-');
    cout << "\n  ";
    for (int p = 0; p < 3; p++) {
        int pad = (cw - 3) / 2;
        cout << string(pad, ' ') << '[' << pegs[p].label << ']' << string(pad, ' ');
    }
    cout << "\n\n";
}

// ── Move ──────────────────────────────────────────────────────────

bool move_disk(int from, int to) {
    if (from == to || pegs[from].empty()) return false;
    if (pegs[from].peek() > pegs[to].peek()) return false;
    pegs[to].push(pegs[from].pop());
    total_moves++;
    return true;
}

// ── Recursive Solver ──────────────────────────────────────────────
//
// Divide and conquer:
//   1. Move top n-1 disks from src to aux  (subproblem)
//   2. Move largest disk from src to dst   (single move)
//   3. Move n-1 disks from aux to dst      (subproblem)
//
// Recurrence: T(n) = 2T(n-1) + 1  →  T(n) = 2^n - 1

void solve_recursive(int n, int src, int dst, int aux, bool step) {
    if (n == 0) return;
    solve_recursive(n - 1, src, aux, dst, step);
    move_disk(src, dst);
    if (step) {
        display();
        cout << "  Disk " << pegs[dst].peek() << ": "
             << char('A' + src) << " -> " << char('A' + dst) << "\n";
        cout << "  Press Enter for next move...";
        string tmp;
        getline(cin, tmp);
    }
    solve_recursive(n - 1, aux, dst, src, step);
}

// ── Iterative Solver ──────────────────────────────────────────────
//
// Eliminates recursion with a parity-based cyclic rule:
//   - Odd steps:  move smallest disk in a fixed cyclic direction
//   - Even steps: make the only legal move not involving smallest disk
//
// Same 2^n - 1 optimal moves. Space: O(1) auxiliary vs O(n) call stack.

void solve_iterative(bool step) {
    int total = optimal();
    int dir = (num_disks % 2 == 1) ? 2 : 1;
    int smallest_at = 0;

    for (int i = 1; i <= total; i++) {
        int from, to;

        if (i & 1) {
            from = smallest_at;
            to   = (smallest_at + dir) % 3;
            move_disk(from, to);
            smallest_at = to;
        } else {
            int a = -1, b = -1;
            for (int j = 0; j < 3; j++)
                if (j != smallest_at) { if (a < 0) a = j; else b = j; }
            if (pegs[a].peek() < pegs[b].peek()) { from = a; to = b; }
            else                                   { from = b; to = a; }
            move_disk(from, to);
        }

        if (step) {
            display();
            cout << "  Disk " << pegs[to].peek() << ": "
                 << char('A' + from) << " -> " << char('A' + to) << "\n";
            cout << "  Press Enter for next move...";
            string tmp;
            getline(cin, tmp);
        }
    }
}

// ── Interactive Play ──────────────────────────────────────────────

int peg_from_char(char c) {
    if (c >= 'A' && c <= 'C') return c - 'A';
    if (c >= 'a' && c <= 'c') return c - 'a';
    return -1;
}

void play() {
    setup();
    display();

    while (pegs[2].size() != num_disks) {
        cout << "  Move (e.g. A C) or Q to quit: ";
        string line;
        if (!getline(cin, line) || line.empty()) continue;
        if (line[0] == 'q' || line[0] == 'Q') return;

        int from = -1, to = -1;
        for (int i = 0; i < (int)line.size(); i++) {
            int idx = peg_from_char(line[i]);
            if (idx >= 0) {
                if (from < 0) from = idx;
                else { to = idx; break; }
            }
        }

        if (from < 0 || to < 0) {
            cout << "  Use two peg letters: A, B, or C\n";
            continue;
        }

        bool ok = move_disk(from, to);
        display();
        if (!ok) cout << "  Invalid! Can't place larger disk on a smaller one.\n";
    }

    cout << "  Solved in " << total_moves
         << " moves! (optimal: " << optimal() << ")\n";
}

// ── Main ──────────────────────────────────────────────────────────

int main() {
    while (true) {
        cout << "\033[2J\033[H"
             << "\n"
             << BOLD << "  TOWER OF HANOI" << RESET
             << DIM  << " — DSA in C++\n" << RESET
             << "\n"
             << "  [1]  Play interactively\n"
             << "  [2]  Recursive solve (step-by-step)\n"
             << "  [3]  Iterative solve (step-by-step)\n"
             << "  [4]  Set disk count  (current: " << num_disks << ")\n"
             << "  [0]  Exit\n\n"
             << "  Choice: ";

        string input;
        if (!getline(cin, input) || input.empty()) continue;

        switch (input[0]) {
        case '1':
            play();
            pause();
            break;

        case '2':
            setup();
            display();
            cout << "  Recursive algorithm — press Enter to begin...";
            { string tmp; getline(cin, tmp); }
            solve_recursive(num_disks, 0, 2, 1, true);
            display();
            cout << "  Done! " << total_moves << " moves"
                 << "  (2^" << num_disks << " - 1 = " << optimal() << ")\n";
            pause();
            break;

        case '3':
            setup();
            display();
            cout << "  Iterative algorithm — press Enter to begin...";
            { string tmp; getline(cin, tmp); }
            solve_iterative(true);
            display();
            cout << "  Done! " << total_moves << " moves"
                 << "  (2^" << num_disks << " - 1 = " << optimal() << ")\n";
            pause();
            break;

        case '4': {
            cout << "  Number of disks (1-" << MAX_DISKS << "): ";
            string buf;
            if (!getline(cin, buf)) break;
            int n = 0;
            for (int i = 0; i < (int)buf.size(); i++)
                if (buf[i] >= '0' && buf[i] <= '9')
                    n = n * 10 + (buf[i] - '0');
            if (n >= 1 && n <= MAX_DISKS) num_disks = n;
            else { cout << "  Invalid. Keeping " << num_disks << " disks.\n"; pause(); }
            break;
        }

        case '0': case 'q': case 'Q':
            return 0;
        }
    }
}
