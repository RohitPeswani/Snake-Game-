#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <algorithm>
using namespace std;

const int WIDTH = 40;
const int HEIGHT = 20;
const int NUM_SNAKES = 2;

int loser = 0; // 1 = Player 1, 2 = Player 2, 3 = Both (Draw)
bool gameOver = false;

struct Point
{
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Point &p) const { return x == p.x && y == p.y; }
};

class Snake
{
public:
    vector<Point> body;
    char dir;
    int score;
    int applesEaten;
    int bombsHit;

    Snake()
    {
        // start with ONLY head
        body.push_back({WIDTH / 2, HEIGHT / 2});
        dir = 'R';
        score = 0;
        applesEaten = 0;
        bombsHit = 0;
    }

    void move()
    {
        Point h = body[0];
        if (dir == 'U')
            h.y--;
        if (dir == 'D')
            h.y++;
        if (dir == 'L')
            h.x--;
        if (dir == 'R')
            h.x++;
        body.insert(body.begin(), h);
        body.pop_back();
    }

    void grow() { body.push_back(body.back()); }

    bool hitSelf() { return find(body.begin() + 1, body.end(), body[0]) != body.end(); }
    bool hitWall() { return body[0].x <= 0 || body[0].x >= WIDTH - 1 || body[0].y <= 0 || body[0].y >= HEIGHT - 1; }
};

class Game
{
public:
    vector<Snake> snakes;
    vector<Point> fruits, rocks, bombs;

    string HEAD = "🐍", BODY = "🟩", FRUIT = "🍎", ROCK = "🪨", BOMB = "💣", WALL = "🟥", EMPTY = "  ";

    Game()
    {
        SetConsoleOutputCP(65001);
        srand(time(0));
        for (int i = 0; i < NUM_SNAKES; i++)
        {
            Snake s;
            if (i == 0)
            {
                // Start Player 1 on the left side, moving right
                s.body[0] = {WIDTH / 3, HEIGHT / 2};
                s.dir = 'R';
            }
            else if (i == 1)
            {
                // Start Player 2 on the right side, moving left
                s.body.clear();
                s.body.push_back({2 * WIDTH / 3, HEIGHT / 2});
                s.dir = 'L';
            }
            snakes.push_back(s);
        }
        spawn(fruits, 6);
        spawn(rocks, 3);
        spawn(bombs, 3);
    }

    bool occupied(Point p)
    {
        for (const auto &s : snakes)
        {
            if (find(s.body.begin(), s.body.end(), p) != s.body.end())
                return true;
        }
        return find(fruits.begin(), fruits.end(), p) != fruits.end() ||
               find(rocks.begin(), rocks.end(), p) != rocks.end() ||
               find(bombs.begin(), bombs.end(), p) != bombs.end();
    }

    void spawn(vector<Point> &v, int count)
    {
        while (count--)
        {
            Point p;
            do
                p = {rand() % (WIDTH - 2) + 1, rand() % (HEIGHT - 2) + 1};
            while (occupied(p));
            v.push_back(p);
        }
    }

    void draw()
    {
        COORD c = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);

        cout << "Player 1 Score: " << snakes[0].score << "   |   Player 2 Score: " << snakes[1].score << "       \n";

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                Point p(x, y);

                if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1)
                {
                    cout << WALL;
                    continue;
                }
                
                bool drawnHead = false;
                for (const auto &s : snakes)
                {
                    if (p == s.body[0])
                    {
                        cout << HEAD;
                        drawnHead = true;
                        break;
                    }
                }
                if (drawnHead)
                    continue;

                bool drawnBody = false;
                for (const auto &s : snakes)
                {
                    if (find(s.body.begin() + 1, s.body.end(), p) != s.body.end())
                    {
                        cout << BODY;
                        drawnBody = true;
                        break;
                    }
                }
                if (drawnBody)
                    continue;

                if (find(fruits.begin(), fruits.end(), p) != fruits.end())
                {
                    cout << FRUIT;
                    continue;
                }
                if (find(rocks.begin(), rocks.end(), p) != rocks.end())
                {
                    cout << ROCK;
                    continue;
                }
                if (find(bombs.begin(), bombs.end(), p) != bombs.end())
                {
                    cout << BOMB;
                    continue;
                }
                cout << EMPTY;
            }
            cout << "\n";
        }
    }

    void input()
    {
        if (_kbhit())
        {
            char k = toupper(_getch());
            if (k == 'X')
                gameOver = true;
            for (auto &snake : snakes)
            {
                if (k == 'W' && snake.dir != 'D')
                    snake.dir = 'U';
                if (k == 'S' && snake.dir != 'U')
                    snake.dir = 'D';
                if (k == 'A' && snake.dir != 'R')
                    snake.dir = 'L';
                if (k == 'D' && snake.dir != 'L')
                    snake.dir = 'R';
            }
        }
    }

    void logic()
    {
        for (auto &snake : snakes)
        {
            snake.move();
        }

        vector<bool> dead(NUM_SNAKES, false);
        for (int i = 0; i < NUM_SNAKES; i++)
        {
            auto &s = snakes[i];
            Point head = s.body[0];

            if (s.hitSelf() || s.hitWall())
            {
                dead[i] = true;
            }

            if (find(rocks.begin(), rocks.end(), head) != rocks.end())
            {
                dead[i] = true;
            }

            for (int j = 0; j < NUM_SNAKES; j++)
            {
                if (i != j)
                {
                    if (find(snakes[j].body.begin(), snakes[j].body.end(), head) != snakes[j].body.end())
                    {
                        dead[i] = true;
                    }
                }
            }
        }

        bool anyDead = false;
        for (int i = 0; i < NUM_SNAKES; i++)
        {
            if (dead[i])
            {
                anyDead = true;
                gameOver = true;
            }
        }

        if (gameOver)
        {
            if (dead[0] && dead[1])
                loser = 3;
            else if (dead[0])
                loser = 1;
            else if (dead[1])
                loser = 2;
            return;
        }

        for (int i = 0; i < NUM_SNAKES; i++)
        {
            auto &snake = snakes[i];
            Point head = snake.body[0];

            auto b = find(bombs.begin(), bombs.end(), head);
            if (b != bombs.end())
            {
                snake.bombsHit++;
                snake.score -= 20;
                if (snake.score < 0)
                    snake.score = 0;

                if (snake.body.size() > 1)
                    snake.body.pop_back();

                bombs.erase(b);
                spawn(bombs, 1);
            }

            auto f = find(fruits.begin(), fruits.end(), head);
            if (f != fruits.end())
            {
                snake.applesEaten++;
                snake.score += 10;
                snake.grow();
                fruits.erase(f);
                spawn(fruits, 1);
            }
        }
    }

    void run()
    {
        while (!gameOver)
        {
            draw();
            input();
            logic();
            Sleep(100);
        }

        system("cls");
        cout << "\n\n   💀 GAME OVER 💀\n\n";
        if (loser == 3)
            cout << "   🤝 DRAW! Both players lost! 🤝\n\n";
        else
            cout << "   ❌ Player " << loser << " Lost! ❌\n\n";

        for (int i = 0; i < NUM_SNAKES; i++)
        {
            cout << "--- Player " << i + 1 << " Stats ---\n";
            cout << "🍎 Apples Eaten : " << snakes[i].applesEaten << "\n";
            cout << "💣 Bombs Hit    : " << snakes[i].bombsHit << "\n";
            cout << "🏆 Final Score  : " << snakes[i].score << "\n\n";
        }
        cout << "Press any key to exit...";
        _getch();
    }
};

int main()
{
    Game game;
    game.run();
}
