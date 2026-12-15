#include "core.cpp"
#include "raylib.h"
#include "platform.cpp"
#include "types.h"

#include "ai.cpp"
    
int main(){
    GameConfig gc(30,20,30,120); 
    GameState game(gc.mapx, gc.mapy);
    Platform pt(game,gc);
    Turn turn = Turn::straight;
    Page page = Page::Home;

    float d_tps = 10.0f;
    float tps = d_tps;
    float interval = 1.0f / tps;
    float timer = 0.0f;
    float pageTimer = 0.0f;

    while (!WindowShouldClose()) {
        Action action = Action::None;
        Page cur_page = page;
        //move
        switch (cur_page){
        case Page::Home:
            action = pt.updateMenu();
            if(action==Action::Start) page = Page::Count;
            break;
        case Page::Setting:
            {page = Page::Home;
            break;}
        case Page::Game:
            {bool isPause = 0;
            timer += GetFrameTime();
            int key = get_KB_Input();
            switch(key){
                case KEY_P:
                page = Page::Pause;
                isPause = 1;
                break;
            case KEY_A:
            case KEY_LEFT:
                turn = Turn::left;
                break;
            case KEY_D:
            case KEY_RIGHT:
                turn = Turn::right;
                break;
            }        
            //tps = IsKeyDown(KEY_SPACE) ? 10.0f : d_tps; 
            interval = 1.0f / tps;
            while (timer >= interval && !isPause){
                timer -= interval;
                //turn = next_move(game);
                switch (game.next(turn)){
                    case (0): break;
                    case (BODY): std::cout << "\nhit self\n"; goto end; 
                    case (WALL): std::cout << "\nhit wall\n"; goto end;
                    case (-1): std::cout << "\nout of range\n"; goto end;
                };
                turn = Turn::straight;
            }
            break;}
        case Page::Pause:
            action = pt.updateMenu();
            if(action==Action::Resume) page = Page::Count;
            pageTimer+=GetFrameTime();
            if(pageTimer>=3.0f){
                pageTimer -= 3.0f;
                page = Page::Count;
            }
            break;
        case Page::Count:
            pageTimer += GetFrameTime();
            if(pageTimer>=3.5f){
                pageTimer = 0;
                page=Page::Game;
            }
            break;
        }
        //draw
        BeginDrawing();
        //ClearBackground(RAYWHITE);
        switch (cur_page){
        case Page::Home:
            pt.draw_home();
            break;
        case Page::Setting:
            break;
        case Page::Game:
            pt.draw_game();
            break;
        case Page::Pause:
            pt.draw_pause();
            break;
        case Page::Count:
            pt.draw_pause();
            if (pageTimer < 1.0f) DrawText("3..",Canva::windowWidth/2,Canva::windowHeight/2,50,BLACK);
            else if (pageTimer < 2.0f) DrawText("2..",Canva::windowWidth/2,Canva::windowHeight/2,50,BLACK);
            else if (pageTimer < 3.0f) DrawText("1..",Canva::windowWidth/2,Canva::windowHeight/2,50,BLACK);
            else DrawText("Go!!",Canva::windowWidth/2,Canva::windowHeight/2,50,BLACK);
            break;
        }
        EndDrawing();

        
    }
    end:
    WaitTime(1.0);
    CloseWindow();
    return 0; 
}
