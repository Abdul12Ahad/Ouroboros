🐍 Ouroboros

Ouroboros is a classic Snake game built using C++ and the Windows Console API. It runs directly inside the VS Code terminal, featuring real-time keyboard controls, a coloured game board, food collection, increasing difficulty, and persistent high scores.

The project was built to explore core C++ concepts through a practical game development project.

Features:

Classic Snake Gameplay — Control the snake and collect food to grow longer.

Keyboard Controls — Use arrow keys or WASD to change direction.

Collision Detection — The game ends when the snake hits a wall or itself.

Score System — Earn one point for every food item collected.

Dynamic Difficulty — The snake gradually gets faster as your score increases.

High Score System — Your best score is saved locally and loaded when you play again.

Restart Option — Restart the game without closing the program.

Coloured Console Interface — ANSI escape sequences provide the game board, snake, and food with different colours.

Technologies Used:

Language: C++ (C++17)

IDE: Visual Studio Code

Compiler: Microsoft Visual C++ (cl.exe)

Platform: Windows

Libraries:

iostream

deque

algorithm

string

random

fstream

windows.h

conio.h

Prerequisites:

Before running the project, make sure you have:

Windows operating system.

Visual Studio Code.

Microsoft Visual Studio with the Desktop development with C++ workload installed.

The Microsoft C++ compiler (cl.exe) available through Developer PowerShell for Visual Studio.

Getting Started:

1. Clone the repository

git clone https://github.com/YOUR_USERNAME/Ouroboros.git

2. Open the project

Navigate to the project directory:

cd Ouroboros

Open it in VS Code:

code .

Important: For the cl compiler to work, open VS Code from Developer PowerShell for VS.

3. Compile the project

Open the VS Code integrated terminal and run:

cl /EHsc /std:c++17 /W4 /Fe:ouroboros.exe ouroboros.cpp

This compiles ouroboros.cpp and generates ouroboros.exe.

4. Run the game

.\ouroboros.exe

Make sure you run the game inside the VS Code terminal because it needs to receive keyboard input.

Controls:

Key

Action

↑

Move Up

↓

Move Down

←

Move Left

→

Move Right

W

Move Up

S

Move Down

A

Move Left

D

Move Right

R

Restart Game

Q

Quit Game

How It Works:

The game follows a simple game loop that repeats four operations:

Input: Read keyboard input.

Update: Update the snake's position and check collisions.

Render: Draw the updated game board.

Wait: Pause briefly before the next update.

The snake's body is maintained using std::deque<Point>, allowing a new head to be added and the tail to be removed efficiently.

Food positions are generated using the C++ random number library. Collision detection uses std::find, while the game state tracks whether the player is playing, has lost, or has won.

The high score is stored in a text file named ouroboros_highscore.txt using file input/output.

Difficulty and Scoring:

The game starts with a movement interval of 140 milliseconds.

Every 4 points, the movement interval decreases by 8 milliseconds.

The minimum movement interval is 60 milliseconds.

The snake therefore becomes faster as the player collects more food.

The game also saves the highest score achieved, so your record remains available across sessions.

Project Structure:

Ouroboros/
│
├── ouroboros.cpp
├── ouroboros.exe
├── ouroboros_highscore.txt
└── README.md

ouroboros.cpp — Main C++ source code containing the game logic.

ouroboros.exe — Compiled Windows executable.

ouroboros_highscore.txt — Stores the best score.

README.md — Project documentation.

Note: The executable and high-score file are generated when you build and play the game.

Concepts Learned:

This project helped explore several fundamental C++ concepts:

Structures and enumerations (struct, enum class)

Classes, objects, and encapsulation

Functions and operator overloading

STL containers (std::deque)

Iterators and algorithms (std::find, std::max)

Random number generation

File handling (std::ifstream, std::ofstream)

Windows console input and output

Game loops and real-time keyboard input

Collision detection and state management

Future Improvements:

Some ideas for extending the project:

Add different difficulty levels.

Introduce obstacles and special food.

Add sound effects.

Create a start menu and pause functionality.

Add multiple game modes.

Built with C++ as a hands-on project to explore game development and strengthen programming fundamentals.

The snake keeps moving. The challenge is to keep it alive. 🐍