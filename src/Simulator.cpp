#include "Simulator.h"
#include "Organism.h"
#include "Food.h"
#include <iostream>
#include <algorithm>
#include <vector>

#include <raylib.h>

Simulator::Simulator()
{
    initialize();
    run();
}

Simulator::~Simulator() {}

void Simulator::run()
{
    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime() * timeScale;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (GetRandomValue(0, 100) < 5)
            organisms.push_back(std::make_unique<Organism>(screenWidth, screenHeight));

        if (GetRandomValue(0, 100) < 2)
            foodSources.push_back(std::make_unique<Food>(screenWidth, screenHeight));

        std::vector<Organism*> organismPtrs;
        organismPtrs.reserve(organisms.size());
        for (auto& organism : organisms)
            organismPtrs.push_back(organism.get());

        std::vector<Food*> foodPtrs;
        foodPtrs.reserve(foodSources.size());
        for (auto& food : foodSources)
            foodPtrs.push_back(food.get());

        for (auto& organism : organisms)
        {
            organism->UpdateAI(organismPtrs, foodPtrs, dt);
            organism->Draw();
        }

        for (auto& food : foodSources)
            food->Draw();

        std::vector<std::unique_ptr<Organism>> newborns;

        for (size_t i = 0; i < organisms.size(); i++)
        {
            for (size_t j = i + 1; j < organisms.size(); j++)
            {
                Organism* a = organisms[i].get();
                Organism* b = organisms[j].get();

                if (a->GetBehavior() != OrganismBehavior::Reproduce && b->GetBehavior() != OrganismBehavior::Reproduce)
                    continue;

                auto childDNA = a->TryReproduceWith(*b, dt);
                if (childDNA.has_value())
                {
                    Vector2 posA = a->GetPosition();
                    Vector2 posB = b->GetPosition();

                    Vector2 spawnPos = {(posA.x + posB.x) * 0.5f, (posA.y + posB.y) * 0.5f};
                    spawnPos.x += (float)GetRandomValue(-10, 10);
                    spawnPos.y += (float)GetRandomValue(-10, 10);

                    newborns.push_back(std::make_unique<Organism>(screenWidth, screenHeight, *childDNA, spawnPos));
                }
            }
        }

        for (auto& n : newborns)
            organisms.push_back(std::move(n));

        organisms.erase(std::remove_if(organisms.begin(),
                                       organisms.end(),
                                       [](const std::unique_ptr<Organism>& o) { return o->IsDead(); }),
                        organisms.end());

        foodSources.erase(std::remove_if(foodSources.begin(),
                                         foodSources.end(),
                                         [](const std::unique_ptr<Food>& f) { return f->IsConsumed(); }),
                          foodSources.end());

        DrawText(TextFormat("Organisms: %d", (int)organisms.size()), 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Newborns: %d", (int)newborns.size()), 10, 40, 20, DARKGRAY);

        int reproCount = 0;
        int canMateCount = 0;
        for (auto& o : organisms)
        {
            if (o->GetBehavior() == OrganismBehavior::Reproduce)
                reproCount++;
            if (o->CanReproduce())
                canMateCount++;
        }

        DrawText(TextFormat("Repro behavior: %d", reproCount), 10, 70, 20, DARKGRAY);
        DrawText(TextFormat("High energy: %d", canMateCount), 10, 100, 20, DARKGRAY);

        EndDrawing();
    }
}

void Simulator::initialize()
{
    InitWindow(screenWidth, screenHeight, "Evolution Simulator");
    SetTargetFPS(60);

    std::cout << "Simulator initialized." << std::endl;
}
