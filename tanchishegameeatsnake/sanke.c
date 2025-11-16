#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include <math.h>
#include <conio.h>
#include <unistd.h>
#include <stdio.h>
#include "sanke.h"

int main()
{

    srand((size_t)time(NULL)); // 延长rand的随机周期

    init_food();
    init_snake();
   

    PlayGame();

    printf("游戏结束！你的得分是：%d\n", score);

    system("pause");
    return 0;
}
void init_food()
{

    food[0] = rand() % WIDE;
    food[1] = rand() % HIGH;
}
void init_snake()
{
    snake.size = 2;
    snake.body[0].x = WIDE / 2;
    snake.body[0].y = HIGH / 2;

    snake.body[1].x = WIDE / 2;
    snake.body[1].y = HIGH / 2 - 1;
}

void showui()
{
    // 显示蛇的位置
    COORD coord;
    
    coord.X = lx;
    coord.Y = ly;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    putchar(' '); // 清除蛇尾
    for (int i = 0; i < snake.size; i++)
    {
        coord.X = snake.body[i].x;
        coord.Y = snake.body[i].y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        if (i == 0)
        {
            putchar('@'); // 蛇头
        }
        else
        {
            putchar('*'); // 蛇身
        }
    }
   
    // 显示食物位置
    coord.X = food[0];
    coord.Y = food[1];
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    putchar('$'); // 食物
}
void initqiang()
{
    // 初始化障碍物
    for(int i = 0; i <= WIDE; i++)
    {
        for(int j = 0; j <= HIGH; j++)
        {
            if(i == 0 || i == WIDE || j == 0 || j == HIGH)
            {
                COORD coord;
                coord.X = i;
                coord.Y = j;
                SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
                putchar('#'); // 墙壁
            }
        }
    }
}
void fenshuzuoyong(int obs_x, int obs_y)
{
    // 分数作用函数（根据分数增加障碍物或加速）
    if(score != 0)
    {
        // 增加障碍物

            
            COORD coord;
            coord.X = obs_x;
            coord.Y = obs_y;
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
            putchar('X'); // 障碍物
            
        

        // 这里可以根据需要实现具体的逻辑
    }
}
void panduan(int* obs_x, int* obs_y)
{
    //判断生成的障碍物是否与蛇身和食物重合：
    while (1)
    {
        int conflict = 0;
        *obs_x = rand() % (WIDE - 2) + 1;
        *obs_y = rand() % (HIGH - 2) + 1;

        // 检查是否与蛇身重合
        for (int i = 0; i < snake.size; i++)
        {
            if (snake.body[i].x == *obs_x && snake.body[i].y == *obs_y)
            {
                conflict = 1;
                break;
            }
        }

        // 检查是否与食物重合
        if (food[0] == *obs_x && food[1] == *obs_y)
        {
            conflict = 1;
        }

        if (!conflict)
        {
            break; // 找到一个不冲突的位置，退出循环
        }
    }

}
void PlayGame()
{
    // 先设置蛇与墙的碰撞检测：
    /*四个约束：碰上下左右*/
    char key = 'd'; // 默认向右移动
   
    while (snake.body[0].x > 0 && snake.body[0].x < WIDE && snake.body[0].y > 0 && snake.body[0].y < HIGH)
    {
        // 游戏进行中
        //使用指针记录障碍物坐标，并且要保证障碍物不出现在蛇身上
        int obs_x = 0;
        int obs_y = 0;
        panduan(&obs_x, &obs_y);
        


       
       
        showui();
        //由于清屏操作，需要在循环中打印边框：
        initqiang();

        while(_kbhit())
        {
            key = _getch();//获取用户输入的方向

        }

        // // 蛇移动：
        // // 方向控制（自己移动，只改变方向）
        int dx = 0, dy = 0;
        switch (key)
        {
        case 'D':
        case 'd':
            dx = 1;
            dy = 0;
            break;
        case 'A':
        case 'a':
            dx = -1;
            dy = 0;
            break;
        case 'W':
        case 'w':
            dx = 0;
            dy = -1;
            break;
        case 'S':
        case 's':
            dx = 0;
            dy = 1;
            break;
        }

        // 是否和自身碰撞：
       
        for (int i = 1; i < snake.size; i++)
        {
            if (snake.body[0].x == snake.body[i].x && snake.body[0].y == snake.body[i].y)
            {
                // 游戏结束
                return;
            }
        }
        //是否撞到障碍物
        if(snake.body[0].x == obs_x && snake.body[0].y == obs_y)
            {
                // 游戏结束
                return;
            }
        // 是否吃到食物
        if (snake.body[0].x == food[0] && snake.body[0].y == food[1])
        {

            // 分数增长
            score++;
            // 根据分数加障碍或加速：
            fenshuzuoyong(obs_x, obs_y);

            // 重新生成食物
            init_food();
            // 蛇变长：如何更新坐标？
            snake.size++;
            // 将前一节身子赋值给后一节身子，并且蛇头向前，从而多了一节身子
        }
        lx = snake.body[snake.size - 1].x;
        ly = snake.body[snake.size - 1].y;
        

        for (int i = snake.size - 1; i > 0; i--)
        {
            snake.body[i] = snake.body[i - 1];
        }

        snake.body[0].x += dx;
        snake.body[0].y += dy;
        
        Sleep(200); // 控制蛇的速度

        //system("cls");
        // cls的作用是清屏，刷新下一次ui
        // 但是cls会导致闪烁,并且无法实现障碍物生成，因此需要优化，即在原位置打印空格覆盖
       
    }
}