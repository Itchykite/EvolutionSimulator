#pragma once

#include <raylib.h>

class Food
{
public:
    Food(float screenWidth, float screenHeight);
    ~Food();

    void Draw();

    const Vector2& GetPosition() const { return position; }

    float GetRadius() const { return radius; }

    float GetEnergyValue() const { return energyValue; }

    bool IsConsumed() const { return consumed; }

    void Consume() { consumed = true; }

private:
    float screen_width;
    float screen_height;

    Vector2 position{};
    float radius = 7.0f;
    float energyValue = 35.0f;
    bool consumed = false;
};
