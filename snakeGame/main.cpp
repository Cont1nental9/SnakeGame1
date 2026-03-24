#include <iostream>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <cstdlib>
//#include <conio.h> outdated
//WILL NOT INVOLVE CLASSES
using namespace std;
bool gameOver;
const int width = 20; //map dimesnsions
const int height = 20; //map dimensions
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir; //HOLD the direction of the snake

//oooo
//o
//o
//oO

int _getch()
{
    struct termios oldt{}, newt{};
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int _kbhit()
{
    static bool inited = false;
    if (!inited)
    {
        termios term{};
        tcgetattr(STDIN_FILENO, &term);
        term.c_lflag &= ~ICANON;
        tcsetattr(STDIN_FILENO, TCSANOW, &term);
        setbuf(stdin, NULL);
        inited = true;
    }
    int bytesWaiting;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    return bytesWaiting;
}
void Setup()
{
    gameOver = false;
    dir = STOP; // snake will not move until command it to move
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
}

void Draw()
{
    system("clear"); // system("cls") not
    for (int i = 0; i < width+2; i++)
        cout << "#";
    cout << endl;

    // printing the map

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            //Creating side walls
            if (j == 0)
                cout << "#";
            if (i == y && j == x)
                //creating snake's head
                cout << "O";
            else if ( i == fruitY && j == fruitX)
                //creating snake's food
                cout << "F";
            else
            {
                bool print = false;
                for (int k = 0; k < nTail; k++)
                {

                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }
                }
                if (!print)
                    cout << " ";
            }


            if (j == width - 1)
                cout << "#";
        }
        cout << endl;
    }

    for (int i = 0; i < width+2; i++)
        cout << "#";
    cout << endl;
    cout << "Score: " << score << endl;
}

void Input()
{
    if (_kbhit())
    {
        switch (_getch())
        {
            case 'a':
                dir = LEFT;
                break;
            case 'd':
                dir = RIGHT;
                break;
            case 'w':
                dir = UP;
                break;
            case 's':
                dir = DOWN;
                break;
            case 'x':
                gameOver = true;
                break;
        }
    }
}

void Logic()
{
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (dir)
    {
    case LEFT:
        x --;
        break;
    case RIGHT:
        x ++;
        break;
    case UP:
        y --;
        break;
    case DOWN:
        y ++;
        break;
    default:
        break;
    }
    if (x > width || x < 0 || y > height || y < 0)
        gameOver = true;
    for (int i = 1; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    if ( x == fruitX && y == fruitY)
    {
        score +=10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
}

int main()
{
    Setup();
    while ( !gameOver )
    {
        Draw();
        Input();
        Logic();
        usleep(1000000);
        //Sleep(10); //sleep(10);
    }
    return 0;
}

