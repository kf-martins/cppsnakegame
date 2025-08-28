#include <iostream>
#include <string>
#include <conio.h>
#include <ctime>
#include <cstdlib>
#include <windows.h>

/**
119 w
97  a
115 s
100 d
*/

using namespace std;

enum Direction {
    UP = 119,
    DOWN = 115,
    LEFT = 97,
    RIGHT = 100

};

Direction getOppositeDirection(Direction dir) {
    switch (dir) {
        case UP: return DOWN;
        case DOWN: return UP;
        case LEFT: return RIGHT;
        case RIGHT: return LEFT;
        default: return dir;
    }
}

bool isValidDirection(int input) {
    return input == UP || input == DOWN || input == LEFT || input == RIGHT;
}

void load(int width, int height) {

    for(int i=0; i<height; i++) {
        for(int j=0; j<width; j++) {
            
            if (i == 0 || i == height-1)
                cout << "\x1b[48;5;240m ";
            else if(j==0 || j==width-1)
                cout << "\x1b[48;5;240m ";
            else
                cout << "\x1b[0m ";
        }
        cout << endl;
    }
    cout << "\x1b[0m";
}

inline void debugGetChar() {
    char c;
    do {
        c = _getch();
        cout << (int)c << endl;
    } while (c != '0');
}

inline void clear(){ 
    cout << "\x1b[2J\x1b[H";
}

inline void posc(int x, int y) {
    //ESC[{line};{column}H 
    cout << "\x1b[" << y << ";" << x << "H";
}

inline void clearPosc(int x, int y) {
    posc(x, y);
    cout << " ";
}

void drawSnake(int x, int y, int score, char head, char body, int** tail) {
    posc(x, y);
    cout << head;
    for(int i = 0; i < score; i++) { 
        posc(tail[i][0], tail[i][1]);
        cout << body;
    }
    // clearPosc(tail[score - 1][0], tail[score - 1][1]);
}

int main() {
    const int height = 20;
    const int width = 40;
    const int max_score = (width-1)*(height-1);

    const char head = '@';
    const char body = '0';
    const char fruit = '*';

    int **tail = new int*[height-1];
    for(int i = 0; i < height-1; i++) {
        tail[i] = new int[width-1];
    }

    int score = 1, speed = 1, x = 20, y = 10, fruitX, fruitY, lastX, lastY, timeSpeed=80;
    bool sprint = false;

    tail[0][0] = x-1;
    tail[0][1] = y-1;
    
    srand(time(0));
    
    fruitX = 2 + rand() % (width-2);
    fruitY = 2 + rand() % (height-2);

    enum Direction dir = RIGHT, lastDir;

    clear();
    load(width, height);

    // cout << dir << endl;
    cout << "\x1b[?25l";

    // debugGetChar();
    char c;
    do {
        Sleep(timeSpeed);
        if (_kbhit()) { 
            c = _getch(); 
        }


        if(isValidDirection(c) && c != getOppositeDirection(lastDir))
            dir = static_cast<Direction>(c);
        else {
            dir = lastDir;
        }

        lastX = tail[score - 1][0];
        lastY = tail[score - 1][1];

        for(int i = score - 1; i > 0; i--) {
            tail[i][0] = tail[i-1][0];
            tail[i][1] = tail[i-1][1];
        }

        tail[0][0] = x;
        tail[0][1] = y;

        if(x == fruitX && y == fruitY) {
            score++;
            fruitX = 2 + rand() % (width-2);
            fruitY = 2 + rand() % (height-2);
        }
        posc(fruitX, fruitY);
        cout << fruit;
        
        if(y >= 2 && y <= height-1 && x >= 2 && x <= width-1) {
            if(c == 32) {
                if(!sprint) {
                    timeSpeed -= 20;
                    sprint = true;
                }
            } else {
                if(sprint) {
                    timeSpeed += 20;
                    sprint = false;
                }
            }

            switch (dir) {
                case RIGHT:
                timeSpeed = 80;
                x += speed;
                break;
            case LEFT:
                timeSpeed = 80;
                x -= speed;
                break;
            case UP:
                timeSpeed = 120;
                y -= speed;
                break;
            case DOWN:
                timeSpeed = 120;
                y += speed;
                break;
            default:
                break;
            }
        } else {
            // Game over!
            //TODO

        }
            
        lastDir = dir;
        
        posc(3, height+3);
        cout << "Score: " << score;

        posc(x, y);
        cout << head;
        
        drawSnake(x, y, score, head, body, tail);
        
        clearPosc(lastX, lastY);



    } while (c != 'b');

    cout << "\x1b[?25h";

    for (int i = 0; i < height-1; ++i) {
        delete[] tail[i]; 
    }
    delete[] tail; 
}