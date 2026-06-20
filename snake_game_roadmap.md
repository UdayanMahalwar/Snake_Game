# Snake Game in C++: Implementation Roadmap

This roadmap outlines the step-by-step process to build a classic console-based Snake Game in C++ on macOS. Since you are building it yourself, this guide provides the architecture, data structures, and macOS-specific input handling details to get you started.

---

## 🛠️ Tech Stack & Key Concepts

1. **Language:** C++17 or newer.
2. **OOP Principles:** Encapsulation (classes for Snake, Food, Board, GameManager), abstraction, and modularity.
3. **Data Structures:** `std::deque` or `std::vector` for the snake's body, representing 2D grid coordinates.
4. **Input Handling:** POSIX termios API (macOS replacement for the Windows-only `<conio.h>`).
5. **Time & Multithreading:** Standard `<chrono>`, `<thread>`, and `<atomic>` for the game loop and non-blocking input.

---

## 📐 Architecture & Class Design

Below is a class structure to organize the code cleanly:

```mermaid
classDiagram
    class Snake {
        -std::deque~pair~int,int~~ body
        -Direction dir
        +move() void
        +grow() void
        +changeDirection(Direction newDir) void
        +checkSelfCollision() bool
        +getBody() deque~pair~int,int~~
    }

    class Food {
        -int x
        -int y
        +generate(int boardWidth, int boardHeight, const Snake& snake) void
        +getX() int
        +getY() int
    }

    class Board {
        -int width
        -int height
        +draw(const Snake& snake, const Food& food, int score, int level) void
        +checkCollision(const Snake& snake) bool
    }

    class GameManager {
        -Snake snake
        -Food food
        -Board board
        -int score
        -int level
        -int speedMs
        -std::atomic~bool~ isRunning
        +startGame() void
        +processInput() void
        +update() void
    }

    GameManager *-- Snake
    GameManager *-- Food
    GameManager *-- Board
```

---

## 📋 Step-by-Step Implementation Guide

### Step 1: Set Up Non-Blocking Input (macOS compatibility)
Since `<conio.h>` (`kbhit()` and `getch()`) is Windows-only, you must implement a macOS-compatible input handler using standard POSIX terminal settings (`termios.h`).

Create an utility class or namespace to toggle non-blocking terminal input:

```cpp
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>

class Keyboard {
public:
    // Disables terminal buffering and echo
    static void initTerminal() {
        struct termios t;
        tcgetattr(STDIN_FILENO, &t);
        t.c_lflag &= ~(ICANON | kECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &t);
        
        // Make stdin non-blocking
        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    }

    // Restores terminal defaults
    static void restoreTerminal() {
        struct termios t;
        tcgetattr(STDIN_FILENO, &t);
        t.c_lflag |= (ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &t);
    }

    // Checks if a key has been pressed (equivalent to kbhit())
    static bool kbhit() {
        int ch = getchar();
        if (ch != EOF) {
            ungetc(ch, stdin);
            return true;
        }
        return false;
    }

    // Gets the pressed key (equivalent to getch())
    static char getch() {
        return getchar();
    }
};
```

---

### Step 2: Implement the `Snake` Class
The snake is represented by a sequence of coordinates. Use `std::deque<std::pair<int, int>>` because:
- Moving forward involves pushing a new head (`push_front`) and removing the tail (`pop_back`).
- Eating food involves pushing a new head (`push_front`) without popping the tail (causing growth).

**Tasks:**
1. Define a `Direction` enum (`UP`, `DOWN`, `LEFT`, `RIGHT`).
2. Implement coordinates update based on current direction.
3. Prevent 180-degree immediate turns (e.g., going `RIGHT` when moving `LEFT`).

---

### Step 3: Implement the `Food` Class
Food is represented by a single point on the board.

**Tasks:**
1. Generate random coordinates within `(1 to width - 2)` and `(1 to height - 2)`.
2. Ensure the generated coordinate does not overlap with any segment of the snake's body.

---

### Step 4: Implement the `Board` and Drawing Logic
Instead of clearing the entire terminal screen which causes flickering, you can:
- Clear the console once using standard ANSI escape codes (`std::cout << "\033[2J\033[H"`).
- Re-render the frame.
- Set boundaries using visual characters (e.g., `#` for walls, `O` for snake head, `o` for body segments, and `*` for food).

---

### Step 5: Implement the `GameManager` and the Main Loop
The game loop should orchestrate everything. 

**Main Game Loop Structure:**
1. Initialize keyboard/terminal modes.
2. While the game is running:
   - Check if a key was pressed using `Keyboard::kbhit()`.
   - Update Snake direction based on key input (`W`, `A`, `S`, `D` or Arrow keys).
   - Move the Snake.
   - Check for collisions (Snake head hitting the wall or itself). If yes, set game over.
   - Check if Snake head is on Food. If yes, call `snake.grow()`, `food.generate()`, increase score.
   - Render the board.
   - Sleep for a duration (e.g., `100ms`). Modify this delay to make the game faster as the level increases.
3. Clean up and restore terminal configuration.

---

### Step 6: Level Progression and Difficulty
Add level-up rules:
- Every 5 fruits eaten, increase the level by 1.
- Reduce the sleep delay by a fixed percentage (e.g., `speedMs = max(30, 150 - (level * 15))`) to make the game faster.

---

## 🚦 Recommended Setup

To get started, create a single standard C++ file `main.cpp` (or split into headers/source files) in your workspace:

```bash
touch main.cpp
```

*Note: Remember to run `Keyboard::restoreTerminal()` when exiting the game, otherwise your terminal echo will remain broken!*
