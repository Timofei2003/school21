#include <stdio.h>

#define WIDTH 80 //ширина
#define HEIGHT 25 // длинна 
#define PADDLE_SIZE 3 // ракетки
#define WINNING_SCORE 21 //счет

typedef struct {
    int x; 
    int y;  
    int score; 
} Player; 

typedef struct {
    int x; 
    int y; 
    int dx; 
    int dy; 
} Ball;

void drawField(Player p1, Player p2, Ball ball) {
    // Отрисовка игровой области
    for (int y = 0; y <= HEIGHT; y++) {
        for (int x = 0; x <= WIDTH; x++) {
            if (x == 0) {
                putchar('|'); // Левая граница
            } else if (x == WIDTH) {
                putchar('|'); // Правая граница
            } else if (y == 0) {
                putchar('-'); // Верхняя граница
            } else if (y == HEIGHT) {
                putchar('-'); // Нижняя граница
            } else if (x == 1 && y >= p1.y && y < p1.y + PADDLE_SIZE) {
                putchar('|'); // Ракетка 1
            } else if (x == WIDTH - 1 && y >= p2.y && y < p2.y + PADDLE_SIZE) {
                putchar('|'); // Ракетка 2
            } else if (x == ball.x && y == ball.y) {
                putchar('O');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
    printf("Player 1 Score: %d | Player 2 Score: %d\n", p1.score, p2.score);
}

void movePaddles(Player *p1, Player *p2, char input) {
    // Управление ракетками
    if (input == 'A' || input == 'a') {
        if (p1->y > 1) p1->y--; // Движение игрока 1 вверх
    } else if (input == 'Z' || input == 'z') {
        if (p1->y < HEIGHT - PADDLE_SIZE) p1->y++; // Движение игрока 1 вниз
    }
    if (input == 'K' || input == 'k') {
        if (p2->y > 1) p2->y--; // Движение игрока 2 вверх
    } else if (input == 'M' || input == 'm') {
        if (p2->y < HEIGHT - PADDLE_SIZE) p2->y++; // Движение игрока 2 вниз
    }
}

void updateBall(Ball *ball, Player *p1, Player *p2) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Проверка ударов о ракетки
    if (ball->x == 1 && ball->y >= p1->y && ball->y < p1->y + PADDLE_SIZE) {
        ball->dx = 1; // Удар о ракетку игрока 1
    }
    if (ball->x == WIDTH - 1 && ball->y >= p2->y && ball->y < p2->y + PADDLE_SIZE) {
        ball->dx = -1; // Удар о ракетку игрока 2
    }

    // Проверка на гол
    if (ball->x < 1) {
        p2->score++; // Игрок 1 забил
        ball->x = WIDTH / 2; // Сброс мяча
        ball->y = HEIGHT / 2;
        ball->dx = 1; // Направление мяча вправо
    }
    if (ball->x > WIDTH - 1) {
        p1->score++; //игрок 2
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dx = -1;
    }

    // Проверка границ мяча
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dy *= -1;
    }
}

int main() {
    Player p1 = {1, HEIGHT / 2 - 1, 0};
    Player p2 = {WIDTH - 1 / HEIGHT / 2 - 1, 0};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    char input;
    
    while (p1.score < WINNING_SCORE && p2.score < WINNING_SCORE) {
        drawField(p1, p2, ball);
        
       
        printf("Enter command (A/Z for Player 1, K/M for Player 2): ");
        input = getchar();
        while (getchar() != '\n');

        movePaddles(&p1, &p2, input);
        updateBall(&ball, &p1, &p2);

        
        printf("\nPress Enter to continue...");
        getchar();
    }

    // Результат игры
    if (p1.score >= WINNING_SCORE) {
        printf("Player 1 Wins!\n");
    } else {
        printf("Player 2 Wins!\n");
    }

    return 0;
}
