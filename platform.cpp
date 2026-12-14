#pragma once
#include "raylib.h"
#include<string>
#include "core.cpp"

struct Canva{
    GameState& gs;
    GameConfig& gc;
    Color block_color[2] = {BLACK,BLACK};
    int x, y, csz;

    Canva(GameState& gss, GameConfig& gcc):
        gs(gss), gc(gcc){
            x = gc.mapx;
            y = gc.mapy;
            csz = gc.cell_sz;
            InitWindow(x * csz, y * csz, "Snake");
            SetTargetFPS(gc.fps);
        }

    void draw_home(){

    }
    void draw_game(){
        int cnt = 0;
        for (int i = 0; i < x; i++){
            for (int j = 0; j < y; j++){
                int dx = i * csz;
                int dy = j * csz;
                DrawRectangle(dx,dy,csz, csz, block_color[cnt]);
                cnt = (cnt + 1) % 2;
            }
            cnt = (cnt + 1) % 2;
        }
        int sz = csz - 6;
        for (int i = 0; i < gs.map_.width; i++){
            for (int j = 0; j < gs.map_.height; j++){
                Color color;
                switch (gs.map_.at(i, j)){
                    case (0): continue;
                    case (BODY): color = BLUE;     break; // body
                    case (HEAD): color = GREEN;    break; // head
                    case (TAIL): color = PURPLE;   break; // tail
                    case (FOOD): color = RED;      break; // food 
                    case (WALL): color = YELLOW;   break; // wall
                }
                int dx = i * csz + 3;
                int dy = j * csz + 3;
                DrawRectangle(dx, dy, sz, sz, color);
            }
        }
    }
};

int get_KB_Input(){
    int last = 0;

    while(int key = GetKeyPressed()){
        if (key == KEY_A || key == KEY_LEFT){
            last = key;
        }else if (key == KEY_D || key == KEY_RIGHT){
            last = key;
        }
    }
    return last;
}
//UI
struct Button{
    Rectangle rect;
    const char* s;
    int fontSize;
    Color buttonColor,textColor;
    bool hovered = false;
    bool pressedHere = false;

    Button(int x, int y, int width = 200, int height = 100,
           Color buttonC = DARKGREEN, const char* s = "Default",
           int fontSize = 30, Color textC = GRAY)
        : rect{float(x), float(y), float(width), float(height)},
          s(s), fontSize(fontSize), buttonColor(buttonC), textColor(textC) {}

    bool update(Vector2 mousePoint, bool isPressed, bool isReleased) {
        hovered = CheckCollisionPointRec(mousePoint, rect);
        if (isPressed) pressedHere = hovered;

        if (isReleased) {
            bool clicked = pressedHere && hovered;
            pressedHere = false;
            return clicked;
        }
        return false;
    }

    void drawButton() const {
        Color fill = pressedHere && hovered ? GREEN : buttonColor;
        int textX = static_cast<int>(rect.x + (rect.width - MeasureText(s, fontSize)) / 2);
        int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2);
        DrawRectangleRounded(rect, 0.3f, 10, fill);
        DrawText(s, textX, textY, fontSize, textColor);
    }
};

class Platform {
    public:
        void drawMenu();
        void drawSettings(const GameConfig& config);
        void drawGame(const GameState& game);
        void drawPause();

    private:
        Button startBtn;
        Button settingsBtn;
        Button exitBtn;
};
