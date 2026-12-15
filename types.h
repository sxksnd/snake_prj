#pragma once

struct Point{
    int x = 0;
    int y = 0;

    Point operator+(const Point& p) { return {x + p.x, y + p.y}; }
    Point operator-(const Point& p) { return {x - p.x, y - p.y}; }
    bool operator==(const Point& p) { return x == p.x && y == p.y; }
    bool operator!=(const Point& p) { return x != p.x || y != p.y; }
};

enum class Turn{left = -1, straight = 0, right = 1};

struct GameConfig{
    int mapx, mapy;
    int cell_sz;
    int fps;

    GameConfig(int mx, int my, int csz, int fpss):mapx(mx),mapy(my),cell_sz(csz),fps(fpss){};
};

enum class Action {
    None,
    Start,
    Settings,
    Exit,
    Resume,
    Back,
};