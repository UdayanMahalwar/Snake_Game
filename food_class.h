#ifndef food_class_h
#define food_class_h
class Snake;
class Food{
    int x_pos;
    int y_pos;
    public:
    Food();
    void Generate(int x , int y , const Snake & snake);
     int GetX() const;
     int GetY() const;
};
#endif