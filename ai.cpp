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

int get_space (Point p, const std::vector<int>& grid, int w, int h){
    std::queue<Point> q;
    std::vector<bool> seen(w * h, false);
    const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
    int x = p.x;
    int y = p.y;
    int count = 0;
    if (x < 0 || x >= w || y < 0 || y >= h) return 0;
    if (grid[y * w + x] == BODY || grid[y * w + x] == HEAD || grid[y * w + x] == WALL) return 0;
 
    q.push(p);
    while (!q.empty()){
        x = q.front().x;
        y = q.front().y;
        q.pop();
        if (seen[y * w + x]) continue;
        seen[y * w + x] = true;
        count++;
        for (int i = 0; i < 4; i++){
            int xx = x + dx[i];
            int yy = y + dy[i];
            if (xx < 0 || xx >= w || yy < 0 || yy >= h) continue;
            if (grid[yy * w + xx] == BODY || grid[yy * w + xx] == HEAD || grid[yy * w + xx] == WALL) continue;
            q.push({xx, yy});
        }
    }
    return count;  
}


Turn turn_to(GameState::Snake& snake, Point goal){
    for (int i = -1; i <= 1; i++){
        Turn t = static_cast<Turn>(i);
        if (snake.new_head(t, false) == goal) return t;
    }
    return Turn::straight;
}

int get_max(int sz, int* tar){
    int res = 0;
    int i = 0; 
    int next;
    while (i < sz - 1){
        next = i + 1;
        if (tar[next] > tar[res]) res = next;
        i++; 
    }
    return res;
}
Turn next_move(GameState& gs){
    const GameState::Map map = gs.map_;
    int w = gs.map_.width;

    Turn t;

    Point food = get_food(gs.map_);
    Point head = gs.snake_.body_.back();
    Point tail = gs.snake_.body_.front();

    // try to reach food
    Point goal = to(head, food, map.map, map.width, map.height);
    if ( goal != Point{-1, -1}) return turn_to(gs.snake_, goal);
    
    //fall back to reaching its own tail    
    std::cout <<"\nfallback\n";
    goal = to(head, tail, map.map, map.width, map.height);
    if ( goal != Point{-1, -1}) return turn_to(gs.snake_, goal);

    //last resort: choose the largest space to go, live a bit longer and hope everything gets fine
    std::cout <<"\nlast resort...\n";
    int space[3] = {};
    for (int i = -1; i <= 1; i++){
        space[i + 1] = get_space(gs.snake_.new_head(static_cast<Turn>(i), false), map.map, map.width, map.height);
    }
    return static_cast<Turn>(get_max(3, space) - 1);
}