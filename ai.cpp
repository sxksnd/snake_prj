#include "core.cpp"
#include <queue>

Point get_food(GameState::Map& map){
    for (int i = 0; i < map.width; i++){
        for (int j = 0; j < map.height; j++){
            if (map.at(i, j) == FOOD) return {i, j};
        }
    }
    return {-1, -1}; // let there be CHAOS
}
Point to (Point p, Point tar, const std::vector<int>& grid, int w, int h){
    std::queue<Point> q;
    std::vector<bool> seen(w * h, false);
    std::vector<int> parent(w * h, -1);
    const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
    int x, y;
    int pp = p.y * w + p.x;
    int count = 0;
    q.push(p);
    while (!q.empty()){
        x = q.front().x;
        y = q.front().y;
        q.pop();
        if (seen[y * w + x]) continue;
        seen[y * w + x] = true;
        for (int i = 0; i < 4; i++){
            int xx = x + dx[i];
            int yy = y + dy[i];
            if (xx < 0 || xx >= w || yy < 0 || yy >= h) continue;
            if (grid[yy * w + xx] == BODY || grid[yy * w + xx] == HEAD || grid[yy * w + xx] == WALL) continue;
            if (tar.x == xx && tar.y == yy){
                int go = yy * w + xx;
                parent[go] = y * w + x;
                while (parent[go] != pp){
                    go = parent[go];
                }
                int xxx = go % w;
                int yyy = (go - xxx) / w;
                return {xxx, yyy};
            }else{
                q.push({xx, yy});
                if (parent[yy * w + xx] == -1) parent[yy * w + xx] = y * w + x;
            }
        }
    }
    return {-1, -1};  
}

Turn turn_to(GameState::Snake& snake, Point goal){
    for (int i = -1; i <= 1; i++){
        Turn t = static_cast<Turn>(i);
        if (snake.new_head(t, false) == goal) return t;
    }
    return Turn::straight;
}

bool safe(GameState& gs, int i){
    Point p = gs.snake_.new_head(static_cast<Turn>(i), false);
    if (gs.out_of_range(p)) return false;
    if (gs.map_.at(p.x, p.y) != 0) return false;
    return true;
}

Turn next_move(GameState& gs){
    const GameState::Map map = gs.map_;
    int w = gs.map_.width;

    Turn t;

    Point food = get_food(gs.map_);
    Point head = gs.snake_.body_.back();
    Point tail = gs.snake_.body_.front();

    // reach food
    Point goal = to(head, food, map.map, map.width, map.height);
    if ( goal != Point{-1, -1}) return turn_to(gs.snake_, goal);
    std::cout <<"\nfallback\n";


    //fall back to reaching its own tail
    goal = to(head, tail, map.map, map.width, map.height);
    if ( goal != Point{-1, -1}) return turn_to(gs.snake_, goal);
    std::cout <<"\ni tried...\n";

    for (int i = -1; i <= 1; i++) if (safe(gs, i)) return static_cast<Turn>(i);
    std::cout <<"\nhow cruel...\n";
    return Turn::straight;
}