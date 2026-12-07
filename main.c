#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdio.h>

// map setup
Rectangle top_edge = (Rectangle){0, 0, 1280, 30};
Rectangle bottom_edge = (Rectangle){0, 690, 1280, 30};
Rectangle left_edge = (Rectangle){0, 0, 30, 720};
Rectangle right_edge = (Rectangle){1250, 0, 30, 720};
Color transparent_gray = (Color){130, 130, 130, 150};
Rectangle middle_line = (Rectangle){635, 30, 10, 660};

typedef struct Player{
    int score;
    int speed;
    Rectangle body;
} Player;

Player initPlayer(){
    Player player;
    player.score = 0;
    player.speed = 350;
    player.body = (Rectangle){150, 315, 20, 90};

    return player;
}

Player initAiPlayer(){
    Player ai_player;
    ai_player.score = 0;
    ai_player.speed = 350;
    ai_player.body = (Rectangle){1110, 315, 20, 90};

    return ai_player;
}

void inputPlayer(Player *player, float dt){
    if(IsKeyDown(KEY_UP)){
        player->body.y -= dt * player->speed;
    }
    if(IsKeyDown(KEY_DOWN)){
        player->body.y += dt * player->speed;
    }
}

void drawPlayer(Player *player){
    DrawRectangleRec(player->body, WHITE);
}

typedef struct Ball{
    int speed;
    int size;
    Rectangle body;
    Vector2 dir;
} Ball;

Ball initBall(){
    Ball ball;
    ball.speed = 425;
    ball.size = 20;
    ball.body = (Rectangle){630, 350, ball.size, ball.size};
    ball.dir.y = 0;
    ball.dir.x = GetRandomValue(-1, 1);

    return ball;
}

void updateBall(Ball *ball, float dt){
    ball->body.x += ball->dir.x * ball->speed * dt;
    ball->body.y += ball->dir.y * ball->speed * dt;
}

void drawBall(Ball *ball){
    DrawRectangleRec(ball->body, WHITE);
}

bool collisions(Player *player, Ball *ball){
    if(CheckCollisionRecs(player->body, top_edge)){
        player->body.y = top_edge.height;
    }
    if(CheckCollisionRecs(player->body, bottom_edge)){
        player->body.y = bottom_edge.y - player->body.height;
    }

    return false;
}

void drawScore(Player *player){
    char score[2];

    snprintf(score, sizeof(score), "%d", player->score);

    if(player->body.x < 640){
        DrawText(score, 580, 50, 50, WHITE);
    }
    if(player->body.x > 640){
        DrawText(score, 675, 50, 50, WHITE);
    }
    
}

int main(){

    InitWindow(1280, 720, "Pong");

    Player main_player = initPlayer();
    Player ai_player = initAiPlayer();
    Ball ball = initBall();

    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(BLACK);

        printf("%fn", ball.dir.x);

        float dt = GetFrameTime();

        drawScore(&main_player);
        drawScore(&ai_player);

        // drawing map
        DrawRectangleRec(top_edge, GRAY);
        DrawRectangleRec(bottom_edge, GRAY);
        DrawRectangleRec(left_edge, GRAY);
        DrawRectangleRec(right_edge, GRAY);
        DrawRectangleRec(middle_line, transparent_gray);
        
        collisions(&main_player, &ball);
        collisions(&ai_player, &ball);

        inputPlayer(&main_player, dt);
        drawPlayer(&main_player);
        drawPlayer(&ai_player);

        updateBall(&ball, dt);
        drawBall(&ball);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}