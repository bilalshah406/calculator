#include "raylib.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

// Calculator memory
char displayText[32] = "0";
double num1 = 0;
char op = '\0';
bool startNew = true;

// Function 1: Do the math (uses pointer *ok for division by zero)
double calculate(double a, double b, char operation, bool *ok)
{
    *ok = true;

    switch (operation) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                *ok = false;
                return 0;
            }
            return a / b;
        default:
            return b;
    }
}

// Function 2: Decide what to do when a button is clicked
void handleButton(char ch)
{
    // 1. Digit button (0-9)
    if (ch >= '0' && ch <= '9') {
        if (startNew || strcmp(displayText, "0") == 0) {
            displayText[0] = ch;
            displayText[1] = '\0';
            startNew = false;
        } else {
            int len = strlen(displayText);
            if (len < 12) {
                displayText[len] = ch;
                displayText[len + 1] = '\0';
            }
        }
    }
    // 2. Clear button (C)
    else if (ch == 'C') {
        strcpy(displayText, "0");
        num1 = 0;
        op = '\0';
        startNew = true;
    }
    // 3. Operator buttons (+, -, *, /)
    else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
        if (strcmp(displayText, "Error") == 0) {
            return;
        }
        num1 = atof(displayText);
        op = ch;
        startNew = true;
    }
    // 4. Equals button (=)
    else if (ch == '=') {
        if (op == '\0') {
            return;
        }

        double num2 = atof(displayText);
        bool ok = true;
        double result = calculate(num1, num2, op, &ok);

        if (ok) {
            if (result == 0) result = 0;
            snprintf(displayText, 32, "%.10g", result);
        } else {
            strcpy(displayText, "Error");
        }

        op = '\0';
        startNew = true;
    }
}

int main()
{
    // Bigger window and layout sizes
    int winW = 460;
    int winH = 620;
    int margin = 20;
    int dispH = 100;
    int btnW = 96;
    int btnH = 106;
    int gap = 12;
    int startX = margin;
    int startY = margin + dispH + margin;

    InitWindow(winW, winH, "Raylib Calculator");
    SetTargetFPS(60);

    char buttons[4][4] = {
        { '7', '8', '9', '/' },
        { '4', '5', '6', '*' },
        { '1', '2', '3', '-' },
        { 'C', '0', '=', '+' }
    };

    while (!WindowShouldClose())
    {
        int mouseX = GetMouseX();
        int mouseY = GetMouseY();
        bool clicked = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        BeginDrawing();
        ClearBackground(BLACK);

        // 1. Bigger display screen
        int dispW = winW - 2 * margin;
        DrawRectangle(margin, margin, dispW, dispH, DARKGRAY);
        int textWidth = MeasureText(displayText, 56);
        DrawText(displayText, margin + dispW - textWidth - 20, margin + 22, 56, WHITE);

        // 2. Bigger 4x4 buttons
        for (int row = 0; row < 4; row++)
        {
            for (int col = 0; col < 4; col++)
            {
                int x = startX + col * (btnW + gap);
                int y = startY + row * (btnH + gap);
                char ch = buttons[row][col];

                Color boxColor = DARKGRAY;
                if (ch == '/' || ch == '*' || ch == '-' || ch == '+') {
                    boxColor = ORANGE;
                } else if (ch == '=') {
                    boxColor = BLUE;
                } else if (ch == 'C') {
                    boxColor = RED;
                }

                DrawRectangle(x, y, btnW, btnH, boxColor);

                if (mouseX >= x && mouseX <= x + btnW &&
                    mouseY >= y && mouseY <= y + btnH)
                {
                    DrawRectangleLines(x, y, btnW, btnH, WHITE);
                    if (clicked) {
                        handleButton(ch);
                    }
                }

                char label[2] = { ch, '\0' };
                int labelW = MeasureText(label, 40);
                DrawText(label, x + (btnW - labelW) / 2, y + 33, 40, WHITE);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}