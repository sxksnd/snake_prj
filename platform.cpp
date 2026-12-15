#pragma once
#include "raylib.h"
#include <algorithm>
#include "core.cpp"

enum class Page{
    Home,
    Setting,
    Game,
    End,
    Pause,
    Scoreboard,
    Count
};

struct Canva {
    static constexpr int windowWidth = 960;
    static constexpr int windowHeight = 720;
    static constexpr int boardSize = 600;
    static constexpr int maxCells = 40;

    GameState& gs;
    Color block_color[2] = {BLACK, BLACK};

    Canva(GameState& game, const GameConfig& config) : gs(game) {
        InitWindow(windowWidth, windowHeight, "Snake");
        SetTargetFPS(config.fps);
    }

    bool validMapSize() const {
        const auto& map = gs.map_;
        return map.width > 0 && map.width <= maxCells &&
               map.height > 0 && map.height <= maxCells;
    }

    void drawMapSizeError() const {
        const char* message = TextFormat("Invalid map size. Maximum is %d x %d.", maxCells, maxCells);
        constexpr int fontSize = 24;
        int x = (windowWidth - MeasureText(message, fontSize)) / 2;
        DrawText(message, x, (windowHeight - fontSize) / 2, fontSize, MAROON);
    }

    void draw_Count(){
        DrawRectangle(0,0,windowWidth,windowHeight,Fade(GRAY,0.7f));
        return;
    }

    void draw_game() {
        ClearBackground(RAYWHITE);
        if (!validMapSize()) {
            drawMapSizeError();
            return;
        }

        //用較長的一邊決定格子大小，讓長方形地圖也能保持正方形格子。
        const int columns = gs.map_.width;
        const int rows = gs.map_.height;
        const int cellSize = boardSize / std::max(columns, rows);
        const int left = (windowWidth - columns * cellSize) / 2;
        const int top = (windowHeight - rows * cellSize) / 2;
        const int inset = cellSize / 10;//留白等比例縮放
        const int size = cellSize - 2 * inset;

        for (int i = 0; i < columns; ++i) {
            for (int j = 0; j < rows; ++j) {
                const int dx = left + i * cellSize;
                const int dy = top + j * cellSize;
                DrawRectangle(dx, dy, cellSize, cellSize, block_color[(i + j) % 2]);

                Color color;
                switch (gs.map_.at(i, j)) {
                    case BODY: color = BLUE;   break;
                    case HEAD: color = GREEN;  break;
                    case TAIL: color = PURPLE; break;
                    case FOOD: color = RED;    break;
                    case WALL: color = YELLOW; break;
                    default: continue;
                }
                DrawRectangle(dx + inset, dy + inset, size, size, color);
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
        }else if(key == KEY_P){
            last = key;
        }
    }
    return last;
}
//UI
struct Button{
    Rectangle rect;
    const char* s = "Default";
    int fontSize = 30;
    Color buttonColor = GREEN,textColor = GRAY,pressColor = DARKGREEN;
    bool hovered = false;
    bool pressedHere = false;

    Button(int x, int y,const char* s = "Default")
        : rect{float(x), float(y), 200, 50},s(s){}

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
        Color isHoveredColor = RAYWHITE;
        Color currentButtonColor = buttonColor;
        float rounded = 0.3f;
        float thickness = 2.0f;

        int textX = static_cast<int>(rect.x + (rect.width - MeasureText(s, fontSize)) / 2);
        int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2);

        if(!hovered){
            isHoveredColor = RAYWHITE;
            currentButtonColor = buttonColor;
        }
        if(hovered && !pressedHere){
            isHoveredColor = BLACK;
            currentButtonColor = buttonColor;
        }
        if(hovered && pressedHere){
            isHoveredColor = BLACK;
            currentButtonColor = pressColor;
        }

        DrawRectangleRounded(rect, rounded, 16, currentButtonColor);
        DrawRectangleRoundedLinesEx(rect,rounded,16,thickness,isHoveredColor);
        DrawText(s, textX, textY, fontSize, textColor);
        return;
    }
};

class Platform {
    public:
        Button startBtn{0,0,"Start"};
        Button settingsBtn{0,0,"Setting"};
        Button exitBtn{0,0,"Quit"};
        Action updateMenu(){
            if (!cnv.validMapSize()) return Action::None;
            Vector2 current_Point = GetMousePosition();
            bool isPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            bool isReleased = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
            Action cur_act = Action::None;
            if(startBtn.update(current_Point,isPressed,isReleased)) cur_act = Action::Start;
            if(settingsBtn.update(current_Point,isPressed,isReleased)) cur_act = Action::Settings;
            if(exitBtn.update(current_Point,isPressed,isReleased)) cur_act = Action::Exit;
            return cur_act;
        }
        Canva cnv;
        Platform(GameState& gs, GameConfig& gc) : cnv(gs, gc) {
            settingsBtn.rect.x = (Canva::windowWidth - settingsBtn.rect.width) / 2;
            settingsBtn.rect.y = (Canva::windowHeight - settingsBtn.rect.height) / 2;
            startBtn.rect.y = settingsBtn.rect.y - startBtn.rect.height - 10;
            startBtn.rect.x = settingsBtn.rect.x;
            exitBtn.rect.y = settingsBtn.rect.y + exitBtn.rect.height + 10;
            exitBtn.rect.x = settingsBtn.rect.x;
        }
        void draw_home(){
            ClearBackground(RAYWHITE);
            if (!cnv.validMapSize()) {
                cnv.drawMapSizeError();
                return;
            }
            startBtn.drawButton();
            settingsBtn.drawButton();
            exitBtn.drawButton();
            return;
        }
        void draw_game(){
            cnv.draw_game();
            return;
        }
        void draw_pause(){
            cnv.draw_game();
            cnv.draw_Count();
            return;
        }
    private:
};
