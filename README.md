# BounceGame

A small paddle-and-ball game written in C++ with [SFML 3](https://www.sfml-dev.org/). Keep the ball in play for as long as you can, on a calm, cream-coloured board.

## Modes

- **Zen:** bounce the ball off your paddle. Each return scores a point, and the ball speeds up every five points. Where the ball lands on the paddle sets the angle it leaves at: the centre sends it straight up, and the edges send it out wide. If you miss, the ball goes back to the paddle, ready for another attempt.
- **Standard:** a high-score mode with buffs and debuffs. *Coming soon.*

## Controls

| Action | Input |
|---|---|
| Choose a mode | Left click |
| Launch the ball | Any key |
| Move the paddle | Left and right arrow keys |
| Return to the menu | Esc |

Your score and high score are shown in the top-left corner. The high score is saved to `highscore.txt` beside the program and kept between sessions.

## Download

Builds are available on the **Releases** page. Extract the whole archive and keep the `assets` folder beside the program.

- **macOS (Apple silicon):** if macOS blocks the game, go to System Settings → Privacy & Security → Open Anyway.
- **Windows (x64):** if SmartScreen appears, click More info → Run anyway.
- **Linux (ARM64):** run `./bouncegame` from inside the extracted folder.

## Building from source

You will need Git, CMake 3.24 or newer, and a C++17 compiler. CMake downloads SFML 3.0.2 automatically, so the first build takes a while.

On Ubuntu, install the dependencies first:

```
sudo apt install git cmake g++ libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev libfreetype-dev libflac-dev libvorbis-dev
```

Then, from the project folder:

```
cmake -S . -B release -DCMAKE_BUILD_TYPE=Release
cmake --build release --config Release
```

The program is placed in `release/` on macOS and Linux, and in `release\Release\` on Windows with Visual Studio.

## Project structure

| File | Purpose |
|---|---|
| `main.cpp` | Window, main loop and switching between screens |
| `common.hpp` | Shared window size, colour and game states |
| `elements.cpp` / `.hpp` | Rounded shapes and text centring |
| `main_menu.cpp` / `.hpp` | Title screen and buttons |
| `zen_mode.cpp` / `.hpp` | Zen mode gameplay |
| `standard_mode.cpp` / `.hpp` | Placeholder for Standard mode |
| `physics.cpp` / `.hpp` | Paddle bounce angle |
| `highscore_calc.cpp` / `.hpp` | Score display and saving high scores |

## Credits

Made by Ayan and Khayrat.

Font: Liberation Sans. Its licence is included in `assets/`.

## Use of AI

AI (Claude) was used substantially in this project as a learning aid and coding assistant: explaining syntax and build tooling, assisting with debugging, and writing portions of the code, including the rounded-rectangle routine, the keyboard-input handling, the paddle bounce calculation, and the restructuring of the project into separate modules, among which was the initial main menu. The paddle, ball and wall mechanics were developed incrementally with its guidance.

This project served as my introduction to C++ game development. In future projects, my intention is to confine AI to research and debugging, with the design and implementation of the code being my own.