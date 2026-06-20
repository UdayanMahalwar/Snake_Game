#ifndef board_class_h
#define board_class_h
class Snake;
class Food;
class Board{
    int width;
    int height;
    public:
    Board(int width , int height);  
    void Draw(const Snake & snake , const Food & food , int score , int level);
    bool Check_collision(const Snake & snake);
};
#endif