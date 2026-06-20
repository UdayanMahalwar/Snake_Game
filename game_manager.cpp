#include "game_manager.h"
#include "snake_class.h"
#include<chrono>
#include<thread>
#include<iostream>
#include<atomic>
GameManager::GameManager() : board(20, 20){
}
void GameManager::StartGame(){
    this->score = 0 ;
    this->level = 0 ;
    this->speedMs = 150 ;
    this->isRunning = true;
    Keyboard :: initTerminal();
    food.Generate(20, 20, snake); 
    while (isRunning) {
        Processinput();
        Update();
        board.Draw(snake, food, score, level);
        std::this_thread::sleep_for(std::chrono::milliseconds(speedMs));
    }   
    Keyboard::restoreTerminal();
    std::cout << "\nGAME OVER\nFinal Score: " << score << "\n";
}
    void GameManager::Processinput() {
        if (Keyboard::KeyPressed()) {
            int ch = Keyboard::getch();
            if (ch == 27) { 
                if (Keyboard::KeyPressed()) {
                    ch = Keyboard::getch();
                    if (ch == 91) { // '[' character
                        if (Keyboard::KeyPressed()) {
                            ch = Keyboard::getch();
                            switch (ch) {
                                case 'A': snake.Change_direction("UP"); break;
                                case 'B': snake.Change_direction("DOWN"); break;
                                case 'D': snake.Change_direction("LEFT"); break;
                                case 'C': snake.Change_direction("RIGHT"); break;
                            }
                        }
                    }
                }
            }
            else if (ch == 224) { 
                if (Keyboard::KeyPressed()) {
                    ch = Keyboard::getch();
                    switch (ch) {
                        case 72: snake.Change_direction("UP"); break;
                        case 80: snake.Change_direction("DOWN"); break;
                        case 75: snake.Change_direction("LEFT"); break;
                        case 77: snake.Change_direction("RIGHT"); break;
                    }
                }
            }
            else {
                if (ch == 'q' || ch == 'Q') {
                    isRunning = false;
                }
                if (ch == 'w' || ch == 'W')      snake.Change_direction("UP");
                else if (ch == 's' || ch == 'S') snake.Change_direction("DOWN");
                else if (ch == 'a' || ch == 'A') snake.Change_direction("LEFT");
                else if (ch == 'd' || ch == 'D') snake.Change_direction("RIGHT");
            }
        }
    }
void GameManager::Update(){
    if(board.Check_collision(snake) || snake.Check_self_collision()) isRunning = false;
    const int food_x = food.GetX();
    const int food_y = food.GetY();
    auto snake_body = snake.getBody();
    int head_Row = snake_body.back().first;
    int head_Col = snake_body.back().second;
    if(head_Row == food_x && head_Col == food_y) 
    {
        snake.Grow();
        score += 10;
        food.Generate(20 , 20, snake);
    }
    else{
        snake.Move();
    }
}