#define WIDE 60
#define HIGH 30

struct BODY{
    int x;
    int y;
};
struct sanke{
    int size;
    struct BODY body[WIDE*HIGH];

}snake;

int food[2] = {0};//用一个一维数组表示食物的坐标来代替结构体
int score = 0;
//偏移坐标：
int dx = 0;
int dy = 0;
//用来记录末坐标：
int lx = 0;
int ly = 0;
void init_food();
void init_snake();
void showui();
void PlayGame();
void initqiang();
void fenshuzuoyong(int obs_x, int obs_y);