#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define INIT_SNAKE_LEN 3

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point body[WIDTH * HEIGHT];
    int size;
    int dx, dy;
} Snake;

typedef struct {
    Point pos;
} Food;

void gotoxy(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void draw_border() {
    for (int x = 0; x <= WIDTH; x++) {
        gotoxy(x, 0); putchar('#');
        gotoxy(x, HEIGHT); putchar('#');
    }
    for (int y = 0; y <= HEIGHT; y++) {
        gotoxy(0, y); putchar('#');
        gotoxy(WIDTH, y); putchar('#');
    }
}

void init_snake(Snake* snake) {
    snake->size = INIT_SNAKE_LEN;
    for (int i = 0; i < snake->size; i++) {
        snake->body[i].x = WIDTH / 2 - i;
        snake->body[i].y = HEIGHT / 2;
    }
    snake->dx = 1;
    snake->dy = 0;
}

void spawn_food(Food* food, Snake* snake) {
    int valid = 0;
    while (!valid) {
        food->pos.x = rand() % (WIDTH - 2) + 1;
        food->pos.y = rand() % (HEIGHT - 2) + 1;
        valid = 1;
        for (int i = 0; i < snake->size; i++) {
            if (snake->body[i].x == food->pos.x && snake->body[i].y == food->pos.y) {
                valid = 0;
                break;
            }
        }
    }
}

void draw_snake(const Snake* snake) {
    for (int i = 0; i < snake->size; i++) {
        gotoxy(snake->body[i].x, snake->body[i].y);
        putchar(i == 0 ? '@' : 'o');
    }
}

void draw_food(const Food* food) {
    gotoxy(food->pos.x, food->pos.y);
    putchar('$');
}

void clear_snake(const Snake* snake) {
    for (int i = 0; i < snake->size; i++) {
        gotoxy(snake->body[i].x, snake->body[i].y);
        putchar(' ');
    }
}

int check_collision(const Snake* snake) {
    // 撞墙
    if (snake->body[0].x <= 0 || snake->body[0].x >= WIDTH ||
        snake->body[0].y <= 0 || snake->body[0].y >= HEIGHT)
        return 1;
    // 撞自己
    for (int i = 1; i < snake->size; i++) {
        if (snake->body[0].x == snake->body[i].x &&
            snake->body[0].y == snake->body[i].y)
            return 1;
    }
    return 0;
}

void move_snake(Snake* snake) {
    for (int i = snake->size - 1; i > 0; i--)
        snake->body[i] = snake->body[i - 1];
    snake->body[0].x += snake->dx;
    snake->body[0].y += snake->dy;
}

int main() {
    Snake snake;
    Food food;
    int score = 0;
    srand((unsigned)time(NULL));
    system("cls");
    draw_border();
    init_snake(&snake);
    spawn_food(&food, &snake);
    draw_food(&food);
    draw_snake(&snake);

    while (1) {
        // 控制方向
        if (_kbhit()) {
            char ch = _getch();
            if ((ch == 'w' || ch == 72) && snake.dy != 1) { snake.dx = 0; snake.dy = -1; }
            else if ((ch == 's' || ch == 80) && snake.dy != -1) { snake.dx = 0; snake.dy = 1; }
            else if ((ch == 'a' || ch == 75) && snake.dx != 1) { snake.dx = -1; snake.dy = 0; }
            else if ((ch == 'd' || ch == 77) && snake.dx != -1) { snake.dx = 1; snake.dy = 0; }
            else if (ch == 27) break; // ESC退出
        }
        clear_snake(&snake);
        move_snake(&snake);

        // 吃食物
        if (snake.body[0].x == food.pos.x && snake.body[0].y == food.pos.y) {
            snake.size++;
            snake.body[snake.size - 1] = snake.body[snake.size - 2];
            score++;
            spawn_food(&food, &snake);
        }

        // 撞墙或撞自己
        if (check_collision(&snake)) {
            gotoxy(WIDTH / 2 - 5, HEIGHT / 2);
            printf("Game Over! Score: %d", score);
            break;
        }

        draw_food(&food);
        draw_snake(&snake);

        gotoxy(0, HEIGHT + 1);
        printf("Score: %d   [WASD/方向键控制, ESC退出]", score);

        Sleep(100); // 控制速度
    }
    gotoxy(0, HEIGHT + 2);
    system("pause");
    return 0;
}