// Programming Fundamentals - GUI Assignment
// Pixel Art Gallery Card (Raylib)
// Student : Muhammad Ali | Reg No: 260201095 | Section: B
// Artwork : "Sniper Scope" (original 24x24 pixel art, 11 colors)

#include "raylib.h"
#include <string>
using namespace std;

const int ROWS = 24;
const int COLS = 24;
const int NUM_COLORS = 11;
const int CELL = 20;                 // size of one pixel cell on screen

// ---------- Window / layout constants ----------
const int WIN_W = 980;
const int WIN_H = 760;
const int FRAME_INSET = 10;          // outer frame distance from window edge
const int PAD = 15;                  // uniform padding / gap between boxes

// Artwork: 0 = background, 1..10 = colors listed in names[]
int art[ROWS][COLS] = {
    { 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0},
    { 0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0},
    { 0,  0,  0,  0,  0,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,  2,  1,  1,  1,  0,  0,  0,  0,  0},
    { 0,  0,  0,  0,  1,  1,  2,  2,  2,  2,  2,  9,  9,  2,  2,  2,  7,  7,  1,  1,  0,  0,  0,  0},
    { 0,  0,  0,  1,  1,  2,  2,  2,  2,  2,  2,  9,  9,  2,  2,  7,  7,  7,  7,  1,  1,  0,  0,  0},
    { 0,  0,  1,  1,  2,  2,  2,  6,  2,  2,  2,  9,  9,  2,  2,  7,  7,  7,  7,  2,  1,  1,  0,  0},
    { 0,  0,  1,  2,  2,  2,  6,  6,  6,  2,  2,  9,  9,  2,  2,  7,  7,  7,  7,  2,  2,  1,  0,  0},
    { 0,  1,  1,  2,  2,  6,  6,  5,  6,  6,  2,  9,  9,  2,  2,  2,  7,  7,  2,  2,  2,  1,  1,  0},
    { 0,  1,  2,  2,  6,  6,  5,  5,  4,  6,  6,  9,  9,  2,  2,  2,  2,  2,  2,  2,  2,  2,  1,  0},
    { 0,  1,  3,  6,  6,  5,  5,  5,  4,  4,  6,  6,  3,  3,  3,  3,  6,  3,  3,  3,  3,  3,  1,  0},
    { 1,  1,  6,  6,  5,  5,  5,  5,  4,  4,  4,  6,  6,  3,  3,  6,  6,  6,  3,  3,  3,  3,  1,  1},
    { 1,  1,  6,  9,  9,  9,  9,  9,  9,  4,  4,  4,  6,  6,  6,  9,  9,  9,  9,  9,  9,  3,  1,  1},
    { 1,  1,  5,  9,  9,  9,  9,  9,  9,  4,  4,  4,  4,  4,  6,  9,  9,  9,  9,  9,  9,  3,  1,  1},
    { 1,  1,  5,  5,  5,  5,  5,  5,  4,  4,  4,  4,  4,  4,  5,  5,  5, 10,  4,  6,  6,  3,  1,  1},
    { 0,  1,  5,  5,  5,  5,  5,  5,  4,  4,  4,  4,  4,  4, 10,  5,  5, 10,  4,  4,  6,  6,  1,  0},
    { 0,  1,  8,  8, 10,  8,  8,  8,  8,  8,  8,  9,  9,  8, 10,  8,  8, 10,  8, 10,  8,  8,  1,  0},
    { 0,  1,  1,  8, 10,  8,  8,  8,  8,  8,  8,  9,  9,  8,  8,  8,  8,  8,  8, 10,  8,  1,  1,  0},
    { 0,  0,  1,  8,  8,  8,  8,  8,  8,  8,  8,  9,  9,  8,  8,  8,  8,  8,  8,  8,  8,  1,  0,  0},
    { 0,  0,  1,  1,  8,  8,  8,  8,  8,  8,  8,  9,  9,  8,  8,  8,  8,  8,  8,  8,  1,  1,  0,  0},
    { 0,  0,  0,  1,  1,  8,  8,  8,  8,  8,  8,  9,  9,  8,  8,  8,  8,  8,  8,  1,  1,  0,  0,  0},
    { 0,  0,  0,  0,  1,  1,  8,  8,  8,  8,  8,  9,  9,  8,  8,  8,  8,  8,  1,  1,  0,  0,  0,  0},
    { 0,  0,  0,  0,  0,  1,  1,  1,  8,  8,  8,  8,  8,  8,  8,  8,  1,  1,  1,  0,  0,  0,  0,  0},
    { 0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0},
    { 0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0}
};

string names[NUM_COLORS] = {
    "Scope Black", "Scope Rim", "Sky Blue", "Sky Light",
    "Mountain Dark", "Mountain Light", "Snow White", "Sun Yellow",
    "Grass Green", "Crosshair Red", "Pine Green"
};

// Maps a color code to an actual color using a switch
Color getColor(int code)
{
    switch (code)
    {
        case 0:  return Color{15, 15, 18, 255};
        case 1:  return Color{95, 100, 112, 255};
        case 2:  return Color{110, 180, 235, 255};
        case 3:  return Color{180, 220, 250, 255};
        case 4:  return Color{70, 80, 95, 255};
        case 5:  return Color{140, 150, 165, 255};
        case 6:  return Color{245, 248, 255, 255};
        case 7:  return Color{255, 210, 60, 255};
        case 8:  return Color{60, 140, 70, 255};
        case 9:  return Color{235, 40, 40, 255};
        case 10: return Color{25, 90, 50, 255};
        default: return MAGENTA;
    }
}

// Draws text so that its right edge is at xRight
void drawTextRight(string text, int xRight, int y, int size, Color c)
{
    int w = MeasureText(text.c_str(), size);
    DrawText(text.c_str(), xRight - w, y, size, c);
}

int main()
{
    // ---------- Count pixels per color by scanning the 2D array ----------
    int counts[NUM_COLORS];
    for (int i = 0; i < NUM_COLORS; i++)
        counts[i] = 0;

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            counts[art[r][c]]++;

    int totalCells = ROWS * COLS;
    int artworkPixels = totalCells - counts[0];
    int colorsUsed = 0;
    for (int i = 0; i < NUM_COLORS; i++)
        if (counts[i] > 0)
            colorsUsed++;

    // ---------- Text data ----------
    string title = "Sniper Scope";
    string theme = "Theme: Shooter & Gaming";
    string studentName = "Muhammad Ali";
    string regNo = "260201095";
    string section = "B";
    string cardLabel = "Pixel Art Gallery Card";

    InitWindow(WIN_W, WIN_H, "Pixel Art Gallery Card - Muhammad Ali");
    SetTargetFPS(60);

    // ---------- Box geometry (all calculated from the constants) ----------
    int frameX = FRAME_INSET, frameY = FRAME_INSET;
    int frameW = WIN_W - 2 * FRAME_INSET, frameH = WIN_H - 2 * FRAME_INSET;

    int innerX = frameX + PAD, innerY = frameY + PAD;
    int innerW = frameW - 2 * PAD, innerH = frameH - 2 * PAD;

    int headerH = 70, footerH = 70;
    int headerX = innerX, headerY = innerY, headerW = innerW;
    int footerX = innerX, footerH2 = footerH, footerW = innerW;
    int footerY = innerY + innerH - footerH;

    int midY = headerY + headerH + PAD;                 // middle area top
    int midH = footerY - PAD - midY;                    // middle area height

    int canvasW = COLS * CELL + 2 * 20;                 // grid + inner padding
    int canvasH = ROWS * CELL + 2 * 20;
    int canvasX = innerX;
    int canvasY = midY + (midH - canvasH) / 2;          // centered vertically
    int gridX = canvasX + 20, gridY = canvasY + 20;

    int legX = canvasX + canvasW + PAD;
    int legY = midY;
    int legW = innerX + innerW - legX;
    int legH = midH;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_S))
            TakeScreenshot("Output.png");

        BeginDrawing();
        ClearBackground(Color{245, 238, 255, 255});

        // 1. Outer frame
        DrawRectangle(frameX, frameY, frameW, frameH, Color{255, 252, 247, 255});
        DrawRectangleLines(frameX, frameY, frameW, frameH, Color{74, 40, 30, 255});
        DrawRectangleLines(frameX + 1, frameY + 1, frameW - 2, frameH - 2, Color{74, 40, 30, 255});

        // 2. Header box
        DrawRectangle(headerX, headerY, headerW, headerH, Color{255, 225, 238, 255});
        DrawRectangleLines(headerX, headerY, headerW, headerH, Color{74, 40, 30, 255});
        int tw = MeasureText(title.c_str(), 34);
        DrawText(title.c_str(), headerX + (headerW - tw) / 2, headerY + 8, 34, Color{74, 40, 30, 255});
        int thw = MeasureText(theme.c_str(), 18);
        DrawText(theme.c_str(), headerX + (headerW - thw) / 2, headerY + 45, 18, Color{120, 70, 60, 255});

        // 3. Pixel art canvas box
        DrawRectangle(canvasX, canvasY, canvasW, canvasH, WHITE);
        DrawRectangleLines(canvasX, canvasY, canvasW, canvasH, Color{74, 40, 30, 255});
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                int x = gridX + c * CELL;
                int y = gridY + r * CELL;
                DrawRectangle(x, y, CELL, CELL, getColor(art[r][c]));
                DrawRectangleLines(x, y, CELL, CELL, Fade(BLACK, 0.18f));
            }
        }
        DrawRectangleLines(gridX - 1, gridY - 1, COLS * CELL + 2, ROWS * CELL + 2, BLACK);

        // 4. Color legend & stats box
        DrawRectangle(legX, legY, legW, legH, WHITE);
        DrawRectangleLines(legX, legY, legW, legH, Color{74, 40, 30, 255});
        DrawText("COLOR LEGEND", legX + 15, legY + 12, 22, Color{74, 40, 30, 255});
        drawTextRight("Pixels", legX + legW - 15, legY + 16, 18, Color{74, 40, 30, 255});
        DrawLine(legX + 10, legY + 42, legX + legW - 10, legY + 42, Color{74, 40, 30, 255});

        for (int i = 0; i < NUM_COLORS; i++)
        {
            int rowY = legY + 52 + i * 28;
            DrawRectangle(legX + 15, rowY, 22, 22, getColor(i));
            DrawRectangleLines(legX + 15, rowY, 22, 22, BLACK);
            DrawText(TextFormat("%d", i), legX + 48, rowY + 3, 18, GRAY);
            DrawText(names[i].c_str(), legX + 75, rowY + 3, 18, BLACK);
            drawTextRight(TextFormat("%d", counts[i]), legX + legW - 15, rowY + 3, 18, BLACK);
        }

        int sumY = legY + 52 + NUM_COLORS * 28 + 10;
        DrawLine(legX + 10, sumY - 6, legX + legW - 10, sumY - 6, Color{74, 40, 30, 255});
        DrawText("SUMMARY", legX + 15, sumY + 4, 20, Color{74, 40, 30, 255});
        DrawText("Total Cells", legX + 15, sumY + 34, 18, BLACK);
        drawTextRight(TextFormat("%d", totalCells), legX + legW - 15, sumY + 34, 18, BLACK);
        DrawText("Artwork Pixels", legX + 15, sumY + 60, 18, BLACK);
        drawTextRight(TextFormat("%d", artworkPixels), legX + legW - 15, sumY + 60, 18, BLACK);
        DrawText("Colors Used", legX + 15, sumY + 86, 18, BLACK);
        drawTextRight(TextFormat("%d", colorsUsed), legX + legW - 15, sumY + 86, 18, BLACK);

        // 5. Footer box
        DrawRectangle(footerX, footerY, footerW, footerH2, Color{255, 225, 238, 255});
        DrawRectangleLines(footerX, footerY, footerW, footerH2, Color{74, 40, 30, 255});
        DrawText(TextFormat("Name: %s", studentName.c_str()), footerX + 20, footerY + 12, 20, Color{74, 40, 30, 255});
        DrawText(TextFormat("Reg No: %s    Section: %s", regNo.c_str(), section.c_str()), footerX + 20, footerY + 40, 20, Color{74, 40, 30, 255});
        drawTextRight(cardLabel, footerX + footerW - 20, footerY + 24, 24, Color{74, 40, 30, 255});

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
