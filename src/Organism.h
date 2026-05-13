#pragma once

#include <raylib.h>
#include <vector>
#include <optional>

class Food;

struct DNA {
    float speed;
    float vision;
    float agression;
    float reproductionEnergy;
    float size;
    float energy;

    Vector2 velocity;
    Color color;
};

enum class OrganismBehavior { Wander, Chase, Flee, Fight, Reproduce, Eat };

class Organism
{
public:
    Organism(int screenWidth, int screenHeight);
    Organism(int screenWidth, int screenHeight, const DNA& childDNA, Vector2 spawnPos);

    ~Organism();

    void Draw();

    const Vector2& GetPosition() const { return position; }

    float GetSize() const { return dna.size; }

    float GetVision() const { return dna.vision; }

    float GetAggression() const { return dna.agression; }

    float GetEnergy() const { return dna.energy; }

    float GetOverallRating() const { return organismOverallRating; }

    float DistanceTo(const Vector2& other) const;

    float DistanceTo(const Organism& other) const { return DistanceTo(other.GetPosition()); }

    float GetRandomSign();

    void MoveTowards(const Vector2& target, float dt);
    void MoveAwayFrom(const Vector2& threat, float dt);

    void ApplyDamage(float dmg)
    {
        dna.energy -= dmg;
        if (dna.energy < 0)
            dna.energy = 0;
    }

    bool IsDead() const { return dna.energy <= 0.0f; }

    bool CanAttack() const { return attackCooldown <= 0.0f; }

    void ResetAttackCooldown() { attackCooldown = 0.5f; }

    OrganismBehavior GetBehavior() const { return behavior; }

    void SetBehavior(OrganismBehavior newBehavior, float lockSeconds = 0.0f)
    {
        behavior = newBehavior;
        if (lockSeconds > behaviorLock)
            behaviorLock = lockSeconds;
    }

    float GetEffectivePower() const;

    std::optional<DNA> TryReproduceWith(Organism& partner, float dt);

    bool CanReproduce() const { return dna.energy > dna.reproductionEnergy * 0.8f; }

    void UpdateAI(const std::vector<Organism*>& organisms, const std::vector<Food*>& foods, float dt);

    void AddEnergy(float amount)
    {
        dna.energy += amount;
        if (dna.energy > 250.0f)
            dna.energy = 250.0f;
    }

    bool IsHungry() const { return dna.energy < dna.reproductionEnergy * 0.6f; }

    bool IsWellFed() const { return dna.energy > dna.reproductionEnergy; }

private:
    float organismOverallRating = 0.0f;

    Vector2 position{};
    DNA dna{};

    int screen_width = 0;
    int screen_height = 0;

    float attackCooldown = 0.0f;
    OrganismBehavior behavior = OrganismBehavior::Wander;

    float behaviorLock = 0.0f;
    float wanderTimer = 0.0f;

    float reproduceTimer = 0.0f;

private:
    float GetRandomFloat(float min, float max);

    float Clamp01(float v) const { return (v < 0.0f) ? 0.0f : (v > 1.0f ? 1.0f : v); }

    float MixTraitDominant(float a, float b, float weightA) const;
    float TraitDominanceWeight(float a, float b, float baseWeightA) const;
    float Mutate(float v, float minV, float maxV, float strength);
    Color MixColor(Color a, Color b, float weightA, float mutateChance);

    void RecomputeRatingAndColor(bool keepExistingColor);
};
