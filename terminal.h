#ifndef terminal_h
#define terminal_h
class Keyboard{
    public:
    static void initTerminal();
    static void restoreTerminal();
    static bool KeyPressed();
    static char getch();
};
#endif