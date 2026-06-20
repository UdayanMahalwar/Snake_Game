#include "food_class.h"
#include <random>
#include "board_class.h"
#include "snake_class.h"
Food :: Food(){
    x_pos = -1;
    y_pos = -1;
}

void Food::Generate(int X , int Y , const Snake&snake){
    static std::random_device rd;
    static std::mt19937 gen(rd());
    while(true){
    std:: uniform_int_distribution<> distX(1, X-2);
    std:: uniform_int_distribution<> distY(1, Y-2);
    int x = distX(gen);
    int y = distY(gen);
    std::pair<int, int> pos = {x, y};
    bool collision = false;
    for(auto it : snake.body)
    {
        if(it == pos)
        {
            collision = true;
            break;
        }
    }
    if(!collision)
    {
        this->x_pos = x;
        this->y_pos = y;
        break;
    }
    }
}
int Food::GetX() const{
    return x_pos;
}
int Food::GetY() const{
    return y_pos;
}