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
    Rectangle prev_body;
} Ball;

void inputAiPlayer(Player *player, Ball *ball){
    player->body.y = (ball->body.y + (ball->body.height / 2)) - 45;
}

Ball initBall(){
    Ball ball;
    ball.speed = 425;
    ball.size = 20;
    ball.body = (Rectangle){630, 350, ball.size, ball.size};
    ball.dir.y = 0;
    ball.dir.x = GetRandomValue(0, 1) * 2 - 1;

    return ball;
}

void updateBall(Ball *ball, float dt){
    ball->prev_body = ball->body;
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
    if(CheckCollisionRecs(ball->body, top_edge)){
        ball->dir.y = -ball->dir.y;
        ball->body.y = top_edge.y + top_edge.height;
    }
    if(CheckCollisionRecs(player->body, bottom_edge)){
        player->body.y = bottom_edge.y - player->body.height;
    }
    if(CheckCollisionRecs(ball->body, bottom_edge)){
        ball->dir.y = -ball->dir.y;
        ball->body.y = bottom_edge.y - ball->body.height;
    }

    if(CheckCollisionRecs(player->body, ball->body)){
        if(ball->prev_body.y + ball->body.height <= player->body.y){
            ball->dir.y = -ball->dir.y;
            ball->body.y = player->body.y - ball->body.height;
        }
        else if(ball->prev_body.y >= player->body.y + player->body.height){
            ball->dir.y = -ball->dir.y;
            ball->body.y = player->body.y + player->body.height;
        }
        else{
            // calculating how far the center of the ball is from the
            // center of the paddle. Can use this to then allow ball to
            // bounce off with different angles instead of just 45 degrees.
            float ball_offset = (((ball->body.y + (ball->size / 2)) - (player->body.y + (player->body.height / 2)))  / 45);
            float angle = ball_offset * 60.0f;
            angle *= DEG2RAD;

            ball->dir = Vector2Rotate(ball->dir, -angle);
            ball->dir.x = -ball->dir.x;
            if(ball->body.x > 640){
                ball->body.x = player->body.x - ball->body.width;
            }
            else{
                ball->body.x = player->body.x + player->body.width;
            }
        }
    }
    return false;
}

bool pointCollisions(Player *player, Player *ai_player, Ball *ball){
    if(CheckCollisionRecs(ball->body, left_edge)){
        ai_player->score += 1;
        return true;
    }
    if(CheckCollisionRecs(ball->body, right_edge)){
        player->score += 1;
        return true;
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

void pointScored(int scored){
    if(scored == 1){
        DrawText("You scored!", 400, 300, 75, WHITE);
        DrawText("Press Enter to continue!", 350, 500, 50, WHITE);
    }
    if(scored == 0){
        DrawText("You got scored on!", 300, 300, 75, WHITE);
        DrawText("Press Enter to continue!", 350, 500, 50, WHITE);
    }
}

void gameEnd(Player *player, Player *ai_player){
    if(player->score > ai_player->score){
        DrawText("YOU WIN!", 400, 300, 75, WHITE);
    }
    else{
        DrawText("YOU LOST", 450, 350, 75, WHITE);
    }
    DrawText("Press Enter to play again!", 300, 500, 50, WHITE);
    
}

int main(){

    InitWindow(1280, 720, "Pong");

    Player main_player = initPlayer();
    Player ai_player = initAiPlayer();
    Ball ball = initBall();

    bool game_end = false;
    bool point_scored = false;
    // 1 if main player scored, 0 if ai scored
    int scored = 0;

    while(!WindowShouldClose()){
        float dt = GetFrameTime();

        BeginDrawing();
        ClearBackground(BLACK);

        if(!point_scored && !game_end){
            inputPlayer(&main_player, dt);
            inputAiPlayer(&ai_player, &ball);
            collisions(&main_player, &ball);
            collisions(&ai_player, &ball);
            updateBall(&ball, dt);

            point_scored = pointCollisions(&main_player, &ai_player, &ball);

            if(point_scored){
                ball.body = ball.prev_body;
                if(ball.body.x < 640){
                    scored = 0;
                }
                else{
                    scored = 1;
                }
            }
        }
        if(game_end){
            if(IsKeyPressed(KEY_ENTER)){
            main_player = initPlayer();
            ai_player = initAiPlayer();
            ball = initBall();

            game_end = false;
            point_scored = false;
            }
        }
        else if(point_scored){
            if(IsKeyPressed(KEY_ENTER)){
            main_player.body = (Rectangle){150, 315, 20, 90};
            ai_player.body = (Rectangle){1110, 315, 20, 90};
            ball = initBall();

            point_scored = false;
            }
        }
        
        drawScore(&main_player);
        drawScore(&ai_player);

        // drawing map
        DrawRectangleRec(top_edge, GRAY);
        DrawRectangleRec(bottom_edge, GRAY);
        DrawRectangleRec(left_edge, GRAY);
        DrawRectangleRec(right_edge, GRAY);
        DrawRectangleRec(middle_line, transparent_gray);
        
        drawPlayer(&main_player);
        drawPlayer(&ai_player);
        drawBall(&ball);

        if(point_scored){
            if(main_player.score == 2 || ai_player.score == 2){
                game_end = true;
                gameEnd(&main_player, &ai_player);

            }
            else{
                pointScored(scored);
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}