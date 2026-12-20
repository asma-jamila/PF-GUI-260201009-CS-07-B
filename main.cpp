#include "raylib.h"
#include <string>
using namespace std;

// This picture is made of 24 rows and 24 columns
const int GRID_SIZE = 24;
int pixels[GRID_SIZE][GRID_SIZE] = {};

Color getPixelColor(int colorCode)
{
    // The number in the artwork chooses one color from this switch.
    switch (colorCode)
    {
        case 0: return Color{20, 27, 54, 255};   // Night sky
        case 1: return Color{255, 244, 190, 255}; // Stars
        case 2: return Color{255, 213, 100, 255}; // Moon
        case 3: return Color{181, 79, 67, 255};   // Roof
        case 4: return Color{100, 57, 52, 255};   // Wood
        case 5: return Color{246, 213, 160, 255}; // Cottage walls
        case 6: return Color{104, 191, 207, 255}; // Windows
        case 7: return Color{222, 165, 81, 255};  // Path
        case 8: return Color{67, 126, 92, 255};   // Grass
        default: return BLACK;
    }
}

int main()
{
    const int screenWidth = 1000;
    const int screenHeight = 760;
    const int cellSize = 21;
    const int gridX = 56;
    const int gridY = 153;

    string artworkTitle = "Moonlit Cottage";
    string artworkTheme = "A quiet home beneath the evening sky";
    string studentName = "Asma Jamila";
    string rollNumber = "260201009";
    string section = "CS-07 (B)";
    string cardLabel = "PROGRAMMING FUNDAMENTALS | PIXEL ART CARD";

    string colorNames[9] = { "Night sky", "Stars", "Moon", "Roof", "Wood",
        "Cottage walls", "Windows", "Path", "Grass" };
    int colorCounts[9] = {};

    // Putting few stars in the sky.
    pixels[2][3] = 1;
    pixels[4][7] = 1;
    pixels[2][12] = 1;
    pixels[6][3] = 1;
    pixels[7][20] = 1;
    pixels[5][10] = 1;
    pixels[9][2] = 1;
    pixels[3][15] = 1;

    // Draw a crescent moon using two small circles of grid cells.
    for (int row = 2; row <= 6; row++)
    {
        for (int col = 17; col <= 21; col++)
        {
            int rowDistance = row - 4;
            int colDistance = col - 19;
            if (rowDistance * rowDistance + colDistance * colDistance <= 5)
            {
                pixels[row][col] = 2;
            }
        }
    }
    // Repaint the left side to make the moon look like a crescent.
    pixels[3][18] = 0;
    pixels[4][18] = 0;
    pixels[5][18] = 0;

    // Draw the triangular roof, widening each row as it goes down.
    for (int row = 8; row <= 12; row++)
    {
        int halfWidth = (row - 8) * 2;
        int leftEdge = 12 - halfWidth;
        int rightEdge = 12 + halfWidth;
        for (int col = leftEdge; col <= rightEdge; col++)
        {
            pixels[row][col] = 3;
        }
        pixels[row][leftEdge] = 4;
        pixels[row][rightEdge] = 4;
    }

    // A short chimney behind the roof.
    for (int row = 7; row <= 9; row++)
    {
        for (int col = 14; col <= 15; col++)
        {
            pixels[row][col] = 4;
        }
    }

    // The rectangular cottage body.
    for (int row = 12; row <= 20; row++)
    {
        for (int col = 6; col <= 18; col++)
        {
            pixels[row][col] = 5;
        }
    }

    // Two blue windows.
    for (int row = 14; row <= 16; row++)
    {
        for (int col = 8; col <= 10; col++)
        {
            pixels[row][col] = 6;
        }
        for (int col = 14; col <= 16; col++)
        {
            pixels[row][col] = 6;
        }
    }

    // A wooden door and a small gold path.
    for (int row = 16; row <= 20; row++)
    {
        for (int col = 11; col <= 13; col++)
        {
            pixels[row][col] = 4;
        }
    }
    pixels[18][13] = 2; // Door knob
    pixels[21][11] = 7;
    pixels[21][12] = 7;
    pixels[22][10] = 7;
    pixels[22][11] = 7;
    pixels[22][12] = 7;
    pixels[22][13] = 7;
    pixels[23][9] = 7;
    pixels[23][10] = 7;
    pixels[23][11] = 7;
    pixels[23][12] = 7;
    pixels[23][13] = 7;
    pixels[23][14] = 7;

    // A strip of grass at the bottom, behind the path.
    for (int row = 21; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            if (pixels[row][col] == 0)
            {
                pixels[row][col] = 8;
            }
        }
    }

    // Count each color by checking every cell in the 2D array.
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            int colorCode = pixels[row][col];
            colorCounts[colorCode]++;
        }
    }

    int colorsUsed = 0;
    int artworkPixels = 0;
    for (int code = 0; code < 9; code++)
    {
        if (colorCounts[code] > 0)
        {
            colorsUsed++;
        }
        if (code != 0)
        {
            artworkPixels += colorCounts[code];
        }
    }

    InitWindow(screenWidth, screenHeight, "Programming Fundamentals Assignment - Pixel Art Card");
    SetTargetFPS(60);
    bool screenshotSaved = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{13, 18, 38, 255});

        // Box 1: outside frame and the even margin around the card.
        DrawRectangleLinesEx(Rectangle{16, 16, 968, 728}, 3, Color{229, 190, 115, 255});

        // Box 2: title and theme.
        DrawRectangleLines(32, 32, 936, 80, Color{229, 190, 115, 255});
        DrawText(artworkTitle.c_str(), 52, 43, 30, RAYWHITE);
        DrawText(artworkTheme.c_str(), 52, 79, 18, Color{190, 202, 222, 255});

        // Box 3: artwork. The nested loops draw every small square.
        DrawRectangleLines(32, 128, 584, 552, Color{229, 190, 115, 255});
        for (int row = 0; row < GRID_SIZE; row++)
        {
            for (int col = 0; col < GRID_SIZE; col++)
            {
                int x = gridX + col * cellSize;
                int y = gridY + row * cellSize;
                Color fillColor = getPixelColor(pixels[row][col]);
                DrawRectangle(x, y, cellSize, cellSize, fillColor);
                DrawRectangleLines(x, y, cellSize, cellSize, Color{44, 48, 69, 255});
            }
        }

        // Box 4: color legend and totals.
        DrawRectangleLines(632, 128, 336, 552, Color{229, 190, 115, 255});
        DrawText("COLOR LEGEND", 652, 145, 22, RAYWHITE);
        for (int code = 0; code < 9; code++)
        {
            int y = 184 + code * 31;
            DrawRectangle(654, y, 22, 22, getPixelColor(code));
            DrawRectangleLines(654, y, 22, 22, RAYWHITE);
            DrawText(colorNames[code].c_str(), 688, y + 2, 17, RAYWHITE);
            DrawText(TextFormat("%d", colorCounts[code]), 906, y + 2, 17, RAYWHITE);
        }

        DrawLine(652, 478, 948, 478, Color{100, 110, 135, 255});
        DrawText("LIVE STATISTICS", 652, 493, 20, RAYWHITE);
        DrawText(TextFormat("Total cells: %d", GRID_SIZE * GRID_SIZE), 652, 526, 17, RAYWHITE);
        DrawText(TextFormat("Artwork pixels: %d", artworkPixels), 652, 554, 17, RAYWHITE);
        DrawText(TextFormat("Colors used: %d", colorsUsed), 652, 582, 17, RAYWHITE);
        DrawText("Counts scanned from grid", 652, 622, 14, Color{190, 202, 222, 255});

        // Box 5: student information and card label.
        DrawRectangleLines(32, 696, 936, 32, Color{229, 190, 115, 255});
        DrawText(TextFormat("Name: %s   |   Roll no.: %s   |   Section: %s", studentName.c_str(), rollNumber.c_str(), section.c_str()),
                 44, 703, 16, RAYWHITE);
        DrawText(cardLabel.c_str(), 602, 703, 12, Color{190, 202, 222, 255});

        EndDrawing();

        
        if (!screenshotSaved)
        {
            TakeScreenshot("output.png");
            screenshotSaved = true;
        }
    }

    CloseWindow();
    return 0;
}
