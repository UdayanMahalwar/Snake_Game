#ifndef game_manager_h
#define game_manager_h
#include "snake_class.h"
#include "food_class.h"
#include "board_class.h"
#include "terminal.h"
class GameManager {
    Snake snake;
    Food food;
    Board board;
    int score ;
    int level;
    int speedMs;
    std::atomic<bool> isRunning;
    public:
    GameManager();
    void StartGame();
    void Processinput();
    void Update();
    
};
#endif
