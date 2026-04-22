#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int RollDie() {
    return (rand() % 6) + 1;
}

int main(void) {
    srand(time(NULL));

    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "2D Dice Betting Game - Raylib");
    SetTargetFPS(60);

    long long balance = 1000;
    long long bet = 100;
    int dice1 = 1, dice2 = 1, sum = 2;
    char message[128] = "Press SPACE to Roll Dice";
    int betType = 1; // 1=Over, 2=Under, 3=Seven

    while (!WindowShouldClose()) {
        // Input
        if (IsKeyPressed(KEY_ONE)) betType = 1; // Over
        if (IsKeyPressed(KEY_TWO)) betType = 2; // Under
        if (IsKeyPressed(KEY_THREE)) betType = 3; // Seven

        if (IsKeyPressed(KEY_SPACE)) {
            dice1 = RollDie();
            dice2 = RollDie();
            sum = dice1 + dice2;

            int won = 0;
            long long payout = 0;

            if (betType == 1 && sum > 7) { won = 1; payout = bet; }
            if (betType == 2 && sum < 7) { won = 1; payout = bet; }
            if (betType == 3 && sum == 7) { won = 1; payout = bet * 4; }

            if (won) {
                balance += payout;
                sprintf(message, "You WON! Dice: %d + %d = %d | Payout +%lld", dice1, dice2, sum, payout);
            } else {
                balance -= bet;
                sprintf(message, "You LOST! Dice: %d + %d = %d | Lost -%lld", dice1, dice2, sum, bet);
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("=== 2D Dice Betting Game ===", 200, 20, 30, DARKBLUE);
        DrawText("Controls: 1=Over, 2=Under, 3=Seven, SPACE=Roll", 150, 60, 20, DARKGRAY);

        // Balance
        char balText[64];
        sprintf(balText, "Balance: %lld", balance);
        DrawText(balText, 20, 100, 25, BLACK);

        // Current bet type
        if (betType == 1) DrawText("Bet Type: Over (sum>7)", 20, 140, 20, BLUE);
        if (betType == 2) DrawText("Bet Type: Under (sum<7)", 20, 140, 20, BLUE);
        if (betType == 3) DrawText("Bet Type: Seven (sum==7)", 20, 140, 20, BLUE);

        // Dice as rectangles
        DrawRectangle(300, 200, 80, 80, LIGHTGRAY);
        DrawRectangle(420, 200, 80, 80, LIGHTGRAY);

        char d1[8], d2[8];
        sprintf(d1, "%d", dice1);
        sprintf(d2, "%d", dice2);
        DrawText(d1, 330, 230, 40, RED);
        DrawText(d2, 450, 230, 40, RED);

        // Message
        DrawText(message, 100, 350, 20, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
