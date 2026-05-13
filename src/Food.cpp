#include "Food.h"

Food::Food(float screenWidth, float screenHeight)
{
    screen_width = screenWidth;
    screen_height = screenHeight;

    position = {(float)GetRandomValue(0, (int)screen_width), (float)GetRandomValue(0, (int)screen_height)};
}

Food::~Food() {}

void Food::Draw()
{
    if (!consumed)
        DrawCircleV(position, radius, GREEN);
}
