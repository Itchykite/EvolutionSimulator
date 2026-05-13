#pragma once
#include <vector>
#include <memory>

class Organism;
class Food;

class Simulator
{
public:
    Simulator();
    ~Simulator();

    void run();

private:
    const int screenWidth = 1920;
    const int screenHeight = 1080;

    float timeScale = 0.35f;

    std::vector<std::unique_ptr<Organism>> organisms;
    std::vector<std::unique_ptr<Food>> foodSources;

    void initialize();
};
