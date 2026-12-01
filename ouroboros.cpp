#define NOMINMAX
#include <windows.h>
#include <conio.h>

#include <deque>
#include <algorithm>
#include <iostream>
#include <string>
#include <random>
#include <fstream>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

using namespace std;

const int WIDTH = 30;
const int HEIGHT = 18;
const char *const HIGHSCORE_FILE = "ouroboros_highscore.txt";

struct Point
{
    int x;
    int y;
};

bool operator==(Point a, Point b)
{
    return (a.x == b.x && a.y == b.y);
}

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

Point step(Point p, Direction d)
{
    switch (d)
    {
    case (Direction::Up):
        return {p.x, p.y - 1};
    case (Direction::Down):
        return {p.x, p.y + 1};
    case (Direction::Left):
        return {p.x - 1, p.y};
    case (Direction::Right):
        return {p.x + 1, p.y};
    }
    return p;
}

Direction opposite(Direction d)
{
    switch (d)
    {
    case Direction::Up:
        return Direction::Down;
    case Direction::Down:
        return Direction::Up;
    case Direction::Left:
        return Direction::Right;
    case Direction::Right:
        return Direction::Left;
    }
    return d;
}

class Game
{
public:
    enum class State
    {
        Playing,
        Dead,
        Won
    };

    Game() : rng_(random_device{}())
    {
        reset();
    }

    void reset()
    {
        snake_.clear();

        for (int i = 0; i < 3; i++)
        {
            snake_.push_back(
                {WIDTH / 2 - i, HEIGHT / 2});
        }
        heading_ = Direction::Right;
        pending_ = Direction::Right;
        score_ = 0;
        state_ = State::Playing;
        placeFood();
    }

    void queueTurn(Direction d)
    {
        if (d != opposite(heading_))
            pending_ = d;
    }

    void update()
    {
        if (state_ != State::Playing)
            return;

        heading_ = pending_;
        Point head = step(snake_.front(), heading_);

        if (head.x < 0 || head.y < 0 || head.x >= WIDTH || head.y >= HEIGHT)
        {
            state_ = State::Dead;
            return;
        }

        bool eating = (head == food_);
        auto bodyEnd = eating ? snake_.end() : snake_.end() - 1;
        if (find(snake_.begin(), bodyEnd, head) != bodyEnd)
        {
            state_ = State::Dead;
            return;
        }

        snake_.push_front(head);
        if (!eating)
        {
            snake_.pop_back();
            return;
        }

        score_++;
        if (static_cast<int>(snake_.size()) == WIDTH * HEIGHT)
            state_ = State::Won;
        else
            placeFood();
    }

    int tickMs() const
    {
        int ms = 140 - (score_ / 4) * 8;
        return std::max(60, ms);
    }

    bool onSnake(Point p) const
    {
        return find(snake_.begin(), snake_.end(), p) != snake_.end();
    }

    Point head() const
    {
        return snake_.front();
    }

    Point food() const
    {
        return food_;
    }

    int score() const
    {
        return score_;
    }

    State state() const
    {
        return state_;
    }

private:
    void placeFood()
    {
        std::uniform_int_distribution<int> randX(0, WIDTH - 1);
        std::uniform_int_distribution<int> randY(0, HEIGHT - 1);
        Point p;
        do
        {
            p = {randX(rng_), randY(rng_)};
        } while (onSnake(p));
        food_ = p;
    }

    deque<Point> snake_;
    Point food_{0, 0};
    Direction heading_ = Direction::Right;
    Direction pending_ = Direction::Right;

    int score_ = 0;
    State state_ = State::Playing;
    std::mt19937 rng_;
};

void enableAnsi()
{
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (out == INVALID_HANDLE_VALUE)
        return;

    if (!GetConsoleMode(out, &mode))
        return;

    SetConsoleMode(out, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

const char *const WALL = "\x1b[100m \x1b[0m";
const char *const HEAD = "\x1b[102m \x1b[0m";
const char *const DEAD_HEAD = "\x1b[101m \x1b[0m";
const char *const BODY = "\x1b[42m \x1b[0m";
const char *const FOOD = "\x1b[41m \x1b[0m";
const char *const EMPTY = " ";
const char *const CLEAR_REST_OF_LINE = "\x1b[K";

std::string renderFrame(const Game &game, int best)
{
    std::string out = "\x1b[H";
    out += "OUROBOROS score: " + std::to_string(game.score()) + " best: " + std::to_string(best) + CLEAR_REST_OF_LINE + "\n";

    for (int i = 0; i < WIDTH + 2; i++)
        out += WALL;
    out += "\n";

    for (int y = 0; y < HEIGHT; y++)
    {
        out += WALL;
        for (int x = 0; x < WIDTH; x++)
        {
            Point p{x, y};
            if (p == game.head())
            {
                out += (game.state() == Game::State::Dead) ? DEAD_HEAD : HEAD;
            }
            else if (game.onSnake(p))
            {
                out += BODY;
            }
            else if (p == game.food())
            {
                out += FOOD;
            }
            else
            {
                out += EMPTY;
            }
        }
        out += WALL;
        out += "\n";
    }

    for (int i = 0; i < WIDTH + 2; i++)
        out += WALL;
    out += "\n";

    switch (game.state())
    {

    case Game::State::Playing:
        out += "arrows / WASD: steer R: restart Q: quit";
        break;
    case Game::State::Dead:
        out += "GAME OVER! R: play again Q: quit";
        break;
    case Game::State::Won:
        out += "YOU WIN! The board is full. R: play again Q: quit";
        break;
    }
    out += CLEAR_REST_OF_LINE;
    out += "\n";
    return out;
}

enum class Key
{
    None,
    Up,
    Down,
    Left,
    Right,
    Restart,
    Quit
};
Key readKey()
{
    if (!_kbhit())
        return Key::None;
    int c = _getch();
    if (c == 0 || c == 224)
    {
        int code = _getch();
        switch (code)
        {
        case 72:
            return Key::Up;
        case 80:
            return Key::Down;
        case 75:
            return Key::Left;
        case 77:
            return Key::Right;
        }
        return Key::None;
    }
    switch (c)
    {
    case 'w':
    case 'W':
        return Key::Up;
    case 's':
    case 'S':
        return Key::Down;
    case 'a':
    case 'A':
        return Key::Left;
    case 'd':
    case 'D':
        return Key::Right;
    case 'r':
    case 'R':
        return Key::Restart;
    case 'q':
    case 'Q':
        return Key::Quit;
    }
    return Key::None;
}

int loadHighScore()
{
    std::ifstream in(HIGHSCORE_FILE);
    int best = 0;
    if (!(in >> best) || best < 0)
        return 0;
    return best;
}

void saveHighScore(int best)
{
    std::ofstream out(HIGHSCORE_FILE);
    out << best << "\n";
}

int main()
{
    enableAnsi();
    int best = loadHighScore();
    const int bestAtStart = best;
    Game game;

    std::cout << "\x1b[2J\x1b[?25l";
    bool running = true;

    while (running)
    {
        Key key = readKey();
        while (key != Key::None)
        {
            switch (key)
            {
            case Key::Up:
                game.queueTurn(Direction::Up);
                break;
            case Key::Down:
                game.queueTurn(Direction::Down);
                break;
            case Key::Left:
                game.queueTurn(Direction::Left);
                break;
            case Key::Right:
                game.queueTurn(Direction::Right);
                break;
            case Key::Restart:
                game.reset();
                break;
            case Key::Quit:
                running = false;
                break;
            case Key::None:
                break;
            }
            key = readKey();
        }

        if (!running)
            break;

        game.update();
        
        best = max(best, game.score());

        cout << renderFrame(game, best) << std::flush;

        Sleep(game.tickMs());
    }

    cout << "\x1b[0m\x1b[?25h";

    if (best > bestAtStart) 
        saveHighScore(best);

    cout << "Thanks for playing! Best score: " << best << "\n";

    return 0;
}