#ifndef snake_class_h
#define snake_class_h
#include "board_class.h"
#include <deque>
#include <string>
class Snake {
public :
    std::deque<std::pair<int,int>>body;
    std::string direction;
    Snake();
    void Move();
    void Grow();
    void Change_direction(std :: string newDirection);
    bool Check_self_collision();
    std::deque<std::pair<int,int>> getBody() const;
};
#endif