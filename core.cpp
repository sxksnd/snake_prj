#pragma once
#include<iostream>
#include<deque>
#include<vector>
#include <stdexcept>
#include <random>

#include "types.h"

#define HEAD 1
#define BODY 2
#define TAIL 3
#define FOOD 4
#define WALL 5

class GameState{
private:
    


public:
    bool out_of_range(Point p){
        return (p.x < 0 || p.x >= map_.width || p.y < 0 || p.y >= map_.height);
    }
    class Snake{
    public:
        enum class Dir{right, down, left, up};
        Dir dir_;
        std::deque<Point> body_; // (tail) -=======> (head)


        Snake(Dir d, std::deque<Point> body) : dir_(d), body_(std::move(body)) {
            if (body_.size() < 2) throw std::invalid_argument("snake needs at least 2 segments");
        }

        Point new_head(Turn t, bool write = true){
            Dir d = turned(dir_, t);
            if (write) dir_ = d;
            return body_.back() + delta(d);
        }
    private:
        Dir turned(Dir d, Turn t){
            return static_cast<Dir>((static_cast<int>(d) + static_cast<int>(t) + 4) % 4);
        }

        Point delta(Dir d){
            switch (d){
                case Dir::right: return {1, 0};
                case Dir::down:  return {0, 1};
                case Dir::left:  return {-1, 0};
                case Dir::up:    return {0, -1};
            }
            return {0, 0};
        }
    };
    struct Map {
        /*
        0: empty
        1: snake body
        2: snake head 
        3: snake tail 
        4: food
        5: wall
        */

        int width, height;
        std::vector<int> map;   // layers[layer][y * width + x]
    
        Map(int w, int h): 
            width(w), height(h),
            map(std::vector<int>(w * h, 0)) {}
    
        int& at(int x, int y) {
            return map[y * width + x];
        }
        // bool clear_at(int x, int y){
        //     for (const auto& l: layers) if (l[y * width + x]) return false;
        //     return true;
        // }
        void rand_place(int v){
            std::vector<Point> empty;
            for (int i = 0; i < width; i++){
                for (int j = 0; j < height; j++){
                    if (map[j * width + i] == 0) empty.push_back({i, j});
                }
            }
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_int_distribution<int> dist(0, empty.size() - 1);
        Point rand = empty[dist(rng)];
        map[rand.y * width + rand.x] = v;
        }
    };

    Map map_;
    Snake snake_;
    GameState(int width, int height,
            Snake::Dir d = Snake::Dir::right,
            std::deque<Point> init = {{1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}}):
        map_(width, height), snake_(d, init){
            draw_snake();
            map_.rand_place(FOOD);
            map_.rand_place(WALL);
            map_.rand_place(WALL);
            map_.rand_place(WALL);
        }
    // main entry
    int next(Turn t){
        bool ate = false;
        Point old_head = snake_.body_.back();
        Point new_head = snake_.new_head(t);
        if (out_of_range(new_head)) return -1;
        switch (map_.at(new_head.x, new_head.y)){
        case (BODY): return BODY;// hit self
        case (WALL): return WALL; // hit wall 
        case (FOOD): ate = true;
        } 
        map_.at(old_head.x, old_head.y) = BODY;
        map_.at(new_head.x, new_head.y) = HEAD;
        snake_.body_.push_back(new_head);

        //ate food
        if (ate){
            map_.rand_place(FOOD);
        }else{
            // pop tail only if food not eaten
            Point old_tail = snake_.body_.front();
            map_.at(old_tail.x, old_tail.y) = 0; 
            Point head = snake_.body_.back();
            map_.at(head.x, head.y) = HEAD; 
            snake_.body_.pop_front();   
            Point new_tail = snake_.body_.front();
            map_.at(new_tail.x, new_tail.y) = TAIL; 
        }
        return 0;
    }

    void draw_snake(){
        for (const Point& p: snake_.body_) map_.at(p.x, p.y) = BODY;
        Point head = snake_.body_.back();
        Point tail = snake_.body_.front();
        map_.at(head.x, head.y) = HEAD;
        map_.at(tail.x, tail.y) = TAIL;
    }
};