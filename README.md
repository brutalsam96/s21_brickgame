# BrickGame Tetris

This project is a C implementation of the classic Tetris game, designed to run in a terminal using the `ncurses` library. It was developed as part of the S21 curriculum, focusing on structured programming principles and the use of finite-state machines (FSM) for game logic.


## Features

*   **Classic Tetris Gameplay:** All standard Tetris mechanics are implemented.
    *   Piece rotation
    *   Horizontal movement
    *   Accelerated drop ("soft drop")
*   **Next Piece Preview:** Shows the next tetromino that will appear.
*   **Line Clearing:** Filled horizontal lines are cleared, and blocks above move down.
*   **Scoring System:**
    *   1 line: 100 points
    *   2 lines: 300 points
    *   3 lines: 700 points
    *   4 lines (a "Tetris"): 1500 points
*   **High Score:** The highest score is saved locally and persists between games.
*   **Leveling System:** The game's speed increases every 600 points, up to level 10.
*   **Game Over:** The game ends when a new piece is blocked at the top of the screen.
*   **Pause/Resume:** The game can be paused and resumed at any time.

## Architecture: Finite-State Machine (FSM)

The game logic is modeled as a finite-state machine to manage different phases of the game cleanly. The states and transitions are as follows:

```
graph TD
  START(("Start")) --> A["Menu"]
  A -->|"Enter / KEY_ENTER"| B["Playing"]
  A -->|"Q / q"| E["Exit"]
  B -->|"p"| C["Pause"]
  C -->|"p"| B
  B -->|"q"| E
  C -->|"q"| E
  B -->|"Lock tetromino then spawn collides"| D["GameOver"]
  D -->|"Any key (ack)"| E
```

*   **Menu:** The initial state, waiting for the player to start or quit.
*   **Playing:** The main game loop where the player controls the falling tetromino.
*   **Pause:** The game is temporarily suspended.
*   **GameOver:** The game has ended..
*   **Exit:** The application is terminated.

## Code Structure

The project is divided into a game logic library and a command-line interface, promoting modularity.

```
src/
├── brick_game/
│   └── tetris/      # Core game logic library (FSM, tetrominoes, etc.)
├── gui/
│   └── cli/         # ncurses-based command-line UI
└── test/            # Unit tests for the game logic
```

## Building and Running

### Dependencies
*   `gcc`
*   `make`
*   `ncurses` library
*   `check` library (for tests)

### Build
From the `src` directory, run:
```bash
make
```
This will create the executable at `build/game_ui`.

### Run
```bash
./build/game_ui
```

### Controls
*   **Left/Right Arrows:** Move the piece horizontally.
*   **Down Arrow:** Speed up the piece's descent.
*   **Spacebar:** Rotate the piece.
*   **p:** Pause/Resume the game.
*   **q:** Quit the game.

## Testing

The core game logic in the `brick_game/tetris` library is covered by unit tests using the `check` framework.

### Run Tests
From the `src` directory, run:
```bash
make test
```

### View Test Coverage
To generate an HTML coverage report (requires `lcov` and `genhtml`):
```bash
make gcov_report
```
The report will be available at `build/coverage/index.html`.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

