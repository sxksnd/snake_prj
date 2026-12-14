#include "core.cpp"
#include "raylib.h"
#include "platform.cpp"
#include "types.h"

#include "ai.cpp"
    
int main(){
    GameConfig gc(20,20,30,120); 
    GameState game(gc.mapx, gc.mapy);

    float d_tps = 120.0f;
    float tps = d_tps;
    float interval = 1.0f / tps;
    float timer = 0.0f;

    Canva cnv(game, gc);
    Button test(100, 100);
    Turn turn = Turn::straight;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        // int key = get_KB_Input();
        // switch(key){
        // case KEY_A:
        // case KEY_LEFT:
        //     turn = Turn::left;
        //     break;
        // case KEY_D:
        // case KEY_RIGHT:
        //     turn = Turn::right;
        //     break;
        // }        
        // tps = IsKeyDown(KEY_SPACE) ? 10.0f : d_tps; 

        
        interval = 1.0f / tps;
        while (timer >= interval){
            timer -= interval;
            turn = next_move(game);
            switch (game.next(turn)){
                case (0): break;
                case (BODY): std::cout << "\nhit self\n"; goto end; 
                case (WALL): std::cout << "\nhit wall\n"; goto end;
                case (-1): std::cout << "\nout of range\n"; goto end;
            };
            turn = Turn::straight;
        }
        // if (test.update(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
        //                 IsMouseButtonReleased(MOUSE_BUTTON_LEFT))) {
        //     TraceLog(LOG_INFO, "Button clicked");
        // }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        //test.drawButton();
        cnv.draw_game();
        EndDrawing();
    }
    end:
    WaitTime(1.0);
    CloseWindow();
    return 0; 
}
