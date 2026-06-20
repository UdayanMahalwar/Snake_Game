#include "terminal.h"
#include<termios.h>
#include<unistd.h>
#include<fcntl.h>
#include<iostream>
#define STDIN_FILENE 0

void Keyboard :: initTerminal(){
        struct termios t;
        tcgetattr(STDIN_FILENO, &t);
        t.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO , TCSANOW , &t);
        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    }
 void Keyboard:: restoreTerminal(){
        struct termios t;
        tcgetattr(STDIN_FILENO, &t);
        t.c_lflag |= (ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &t);
    }

bool Keyboard:: KeyPressed()
    {
        int ch = getchar();
        if(ch != EOF){
            ungetc(ch , stdin);
            return true;
        }
        return false;
    }
char Keyboard::getch() {
        return getchar();
    }