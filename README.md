# Tower of Hanoi — DSA in C++

A terminal-based Tower of Hanoi implementation showcasing two core DSA approaches: **recursive divide-and-conquer** and an **iterative parity-based algorithm**. Features colorful ANSI-rendered pegs and an interactive play mode.

## Features

- **Interactive play** — move disks between pegs by typing peg letters (e.g. `A C`)
- **Recursive solver** — classic divide-and-conquer with step-by-step visualization
- **Iterative solver** — parity-based cyclic algorithm, no recursion overhead
- **Configurable disk count** — 1 to 10 disks
- **Colored disks** — each disk rendered in a distinct ANSI color

## DSA Concepts

| Concept | Where |
|---|---|
| Array-based stack (LIFO) | Each peg is a bounded stack with push/pop/peek |
| Recursion & divide-and-conquer | `solve_recursive` — T(n) = 2T(n−1) + 1 → O(2ⁿ) |
| Iterative simulation | `solve_iterative` — same O(2ⁿ) moves, O(1) auxiliary space |

## Build & Run

```bash
g++ -o hanoi hanoi.cpp
./hanoi
```

Requires a C++11 (or later) compiler and a terminal with ANSI color support.

## Usage

```
  TOWER OF HANOI — DSA in C++

  [1]  Play interactively
  [2]  Recursive solve (step-by-step)
  [3]  Iterative solve (step-by-step)
  [4]  Set disk count
  [0]  Exit
```

- **Option 1** — Solve it yourself. Enter moves as two peg letters (`A B`, `B C`, etc.). The game enforces the rule: no larger disk on a smaller one.
- **Option 2** — Watch the recursive algorithm solve it one move at a time.
- **Option 3** — Watch the iterative algorithm solve it one move at a time.
- **Option 4** — Change the number of disks (1–10). More disks = exponentially more moves.

## How It Works

### Recursive

1. Move the top *n − 1* disks from source to auxiliary peg.
2. Move the largest disk from source to destination.
3. Move *n − 1* disks from auxiliary to destination.

This yields the minimum **2ⁿ − 1** moves.

### Iterative

On each step:

- **Odd steps** — move the smallest disk one peg in a fixed cyclic direction.
- **Even steps** — make the only legal move that doesn't involve the smallest disk.

Same optimal move count, but uses O(1) extra space instead of an O(n) call stack.
