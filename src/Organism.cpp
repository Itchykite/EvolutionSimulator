#include "Organism.h"
#include "Food.h"

#include <iostream>
#include <random>
#include <cmath>

#include <raylib.h>

float Organism::GetRandomFloat(float min, float max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(min, max);
    return dis(gen);
}

float Organism::GetRandomSign() { return (GetRandomValue(0, 1) == 0) ? -1.0f : 1.0f; }

float Organism::DistanceTo(const Vector2& other) const
{
    float dx = position.x - other.x;
    float dy = position.y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

void Organism::MoveTowards(const Vector2& target, float dt)
{
    Vector2 dir = {target.x - position.x, target.y - position.y};
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0001f)
    {
        dir.x /= len;
        dir.y /= len;
    }

    position.x += dir.x * dna.speed * 60.0f * dt;
    position.y += dir.y * dna.speed * 60.0f * dt;

    if (position.x < 0)
        position.x = 0;
    if (position.x > screen_width)
        position.x = (float)screen_width;
    if (position.y < 0)
        position.y = 0;
    if (position.y > screen_height)
        position.y = (float)screen_height;

    dna.energy -= 0.5f * dt * 60.0f;
}

void Organism::MoveAwayFrom(const Vector2& threat, float dt)
{
    Vector2 dir = {position.x - threat.x, position.y - threat.y};
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0001f)
    {
        dir.x /= len;
        dir.y /= len;
    }

    position.x += dir.x * dna.speed * 60.0f * dt;
    position.y += dir.y * dna.speed * 60.0f * dt;

    if (position.x < 0)
        position.x = 0;
    if (position.x > screen_width)
        position.x = (float)screen_width;
    if (position.y < 0)
        position.y = 0;
    if (position.y > screen_height)
        position.y = (float)screen_height;

    dna.energy -= 0.6 * dt * 60.0f;
}

float Organism::GetEffectivePower() const
{
    float base =
        dna.speed * 0.2f + dna.vision * 0.3f + dna.agression * 0.2f + dna.reproductionEnergy * 0.2f + dna.size * 0.1f;

    float energyFactor = dna.energy / 100.0f;
    if (energyFactor < 0.3f)
        energyFactor = 0.3f;
    if (energyFactor > 1.3f)
        energyFactor = 1.3f;

    return base * energyFactor;
}

float Organism::MixTraitDominant(float a, float b, float weightA) const { return a * weightA + b * (1.0f - weightA); }

float Organism::TraitDominanceWeight(float a, float b, float baseWeightA) const
{
    float denom = std::fabs(a) + std::fabs(b) + 0.0001f;
    float relDiff = std::fabs(a - b) / denom; // 0..~1

    float bias = 0.15f * relDiff;

    float w = baseWeightA;
    if (a > b)
        w += bias;
    else if (a < b)
        w -= bias;

    if (w < 0.05f)
        w = 0.05f;
    if (w > 0.95f)
        w = 0.95f;
    return w;
}

float Organism::Mutate(float v, float minV, float maxV, float strength)
{
    float range = maxV - minV;
    float delta = GetRandomFloat(-1.0f, 1.0f) * (range * strength);
    float out = v + delta;
    if (out < minV)
        out = minV;
    if (out > maxV)
        out = maxV;
    return out;
}

Color Organism::MixColor(Color a, Color b, float weightA, float mutateChance)
{
    auto lerpU8 = [&](unsigned char x, unsigned char y, float t) -> unsigned char {
        float v = x * t + y * (1.0f - t);
        if (v < 0)
            v = 0;
        if (v > 255)
            v = 255;
        return (unsigned char)(v);
    };

    Color c;
    c.r = lerpU8(a.r, b.r, weightA);
    c.g = lerpU8(a.g, b.g, weightA);
    c.b = lerpU8(a.b, b.b, weightA);
    c.a = 255;

    if (GetRandomFloat(0.0f, 1.0f) < mutateChance)
    {
        c.r = (unsigned char)GetRandomValue(0, 255);
        c.g = (unsigned char)GetRandomValue(0, 255);
        c.b = (unsigned char)GetRandomValue(0, 255);
        c.a = 255;
    }

    return c;
}

void Organism::RecomputeRatingAndColor(bool keepExistingColor)
{
    organismOverallRating =
        dna.speed * 0.2f + dna.vision * 0.3f + dna.agression * 0.2f + dna.reproductionEnergy * 0.2f + dna.size * 0.1f;

    if (!keepExistingColor)
    {
        if (organismOverallRating < 50.0f)
            dna.color = RED;
        else if (organismOverallRating < 100.0f)
            dna.color = ORANGE;
        else if (organismOverallRating < 150.0f)
            dna.color = YELLOW;
        else if (organismOverallRating < 200.0f)
            dna.color = GREEN;
        else
            dna.color = BLUE;
    }
}

Organism::Organism(int screenWidth, int screenHeight)
{
    screen_width = screenWidth;
    screen_height = screenHeight;

    position = {(float)GetRandomValue(0, screen_width), (float)GetRandomValue(0, screen_height)};
    dna.velocity = {0, 0};

    dna.speed = (float)GetRandomValue(1, 5);
    dna.vision = (float)GetRandomValue(50, 200);
    dna.agression = (float)GetRandomValue(0, 100) / 100.0f;
    dna.reproductionEnergy = (float)GetRandomValue(100, 200);
    dna.size = (float)GetRandomValue(5, 25);
    dna.energy = (float)GetRandomValue(140, 220);

    RecomputeRatingAndColor(false);

    dna.velocity.x = GetRandomFloat(-1.0f, 1.0f);
    dna.velocity.y = GetRandomFloat(-1.0f, 1.0f);
    wanderTimer = GetRandomFloat(0.2f, 0.8f);

    std::cout << "Organism created at (" << position.x << "," << position.y << ") rating=" << organismOverallRating
              << " energy=" << dna.energy << " aggression=" << dna.agression << "\n";
}

Organism::Organism(int screenWidth, int screenHeight, const DNA& childDNA, Vector2 spawnPos)
{
    screen_width = screenWidth;
    screen_height = screenHeight;

    position = spawnPos;
    dna = childDNA;

    dna.velocity = {0, 0};
    if (dna.color.a == 0)
        dna.color.a = 255;

    RecomputeRatingAndColor(true);

    dna.velocity.x = GetRandomFloat(-1.0f, 1.0f);
    dna.velocity.y = GetRandomFloat(-1.0f, 1.0f);
    wanderTimer = GetRandomFloat(0.2f, 0.8f);
}

Organism::~Organism() {}

std::optional<DNA> Organism::TryReproduceWith(Organism& other, float dt)
{
    bool canSelf = CanReproduce();
    bool canOther = other.CanReproduce();
    if (!canSelf || !canOther)
    {
        reproduceTimer = 0.0f;
        return std::nullopt;
    }

    float overlapRange = (dna.size + other.dna.size) * 0.8f;
    if (DistanceTo(other) > overlapRange)
    {
        reproduceTimer = 0.0f;
        return std::nullopt;
    }

    reproduceTimer += dt;
    const float timeNeeded = 0.0f;
    if (reproduceTimer < timeNeeded)
        return std::nullopt;

    reproduceTimer = 0.0f;

    float rA = GetOverallRating();
    float rB = other.GetOverallRating();
    float baseWeightA = rA / (rA + rB + 0.0001f);

    DNA child{};

    float wSpeed = TraitDominanceWeight(dna.speed, other.dna.speed, baseWeightA);
    float wVision = TraitDominanceWeight(dna.vision, other.dna.vision, baseWeightA);
    float wAgg = TraitDominanceWeight(dna.agression, other.dna.agression, baseWeightA);
    float wRep = TraitDominanceWeight(dna.reproductionEnergy, other.dna.reproductionEnergy, baseWeightA);
    float wSize = TraitDominanceWeight(dna.size, other.dna.size, baseWeightA);

    child.speed = MixTraitDominant(dna.speed, other.dna.speed, wSpeed);
    child.vision = MixTraitDominant(dna.vision, other.dna.vision, wVision);
    child.agression = MixTraitDominant(dna.agression, other.dna.agression, wAgg);
    child.reproductionEnergy = MixTraitDominant(dna.reproductionEnergy, other.dna.reproductionEnergy, wRep);
    child.size = MixTraitDominant(dna.size, other.dna.size, wSize);

    child.speed = Mutate(child.speed, 1.0f, 5.0f, 0.08f);
    child.vision = Mutate(child.vision, 50.0f, 200.0f, 0.06f);
    child.agression = Mutate(child.agression, 0.0f, 1.0f, 0.10f);
    child.reproductionEnergy = Mutate(child.reproductionEnergy, 100.0f, 200.0f, 0.06f);
    child.size = Mutate(child.size, 5.0f, 25.0f, 0.08f);

    child.energy = (dna.energy + other.dna.energy) * 0.25f;
    if (child.energy < 30.0f)
        child.energy = 30.0f;
    if (child.energy > 140.0f)
        child.energy = 140.0f;

    child.velocity = {0, 0};

    child.color = MixColor(dna.color, other.dna.color, baseWeightA, 0.02f);

    dna.energy -= dna.reproductionEnergy * 0.4f;
    other.dna.energy -= other.dna.reproductionEnergy * 0.4f;
    if (dna.energy < 0)
        dna.energy = 0;
    if (other.dna.energy < 0)
        other.dna.energy = 0;

    return child;
}

void Organism::UpdateAI(const std::vector<Organism*>& others, const std::vector<Food*>& foods, float dt)
{
    attackCooldown -= dt;
    if (attackCooldown < 0)
        attackCooldown = 0;

    behaviorLock -= dt;
    if (behaviorLock < 0)
        behaviorLock = 0;

    Organism* nearestThreat = nullptr;
    Organism* nearestPrey = nullptr;
    Organism* nearestPartner = nullptr;
    Organism* nearestNeutral = nullptr;
    Food* nearestFood = nullptr;

    float threatDist = 1e9f, preyDist = 1e9f, partnerDist = 1e9f, neutralDist = 1e9f, foodDist = 1e9f;

    const float myPower = GetEffectivePower();
    const bool hungry = IsHungry();
    const bool wellFed = IsWellFed();

    for (auto* o : others)
    {
        if (o == this)
            continue;

        float d = DistanceTo(*o);
        if (d > dna.vision)
            continue;

        const float otherPower = o->GetEffectivePower();

        bool canMateSelf = CanReproduce();
        bool canMateOther = o->CanReproduce();
        bool similarPower = (otherPower >= myPower * 0.6f && otherPower <= myPower * 1.4f);
        bool isThreat = (otherPower > myPower * 1.8f);
        bool isPrey = (otherPower < myPower * 0.5f);
        bool isPartner = similarPower && canMateSelf && canMateOther;

        if (isThreat && d < threatDist)
        {
            threatDist = d;
            nearestThreat = o;
        }
        else if (isPrey && d < preyDist)
        {
            preyDist = d;
            nearestPrey = o;
        }
        else if (isPartner && d < partnerDist)
        {
            partnerDist = d;
            nearestPartner = o;
        }
        else if (d < neutralDist)
        {
            neutralDist = d;
            nearestNeutral = o;
        }
    }

    for (auto* food : foods)
    {
        if (!food || food->IsConsumed())
            continue;

        float d = DistanceTo(food->GetPosition());
        if (d <= dna.vision && d < foodDist)
        {
            foodDist = d;
            nearestFood = food;
        }
    }

    if (nearestThreat && hungry)
    {
        behavior = OrganismBehavior::Flee;
        MoveAwayFrom(nearestThreat->GetPosition(), dt);
        return;
    }

    if (hungry && nearestFood)
    {
        float eatRange = dna.size + nearestFood->GetRadius();

        if (DistanceTo(nearestFood->GetPosition()) <= eatRange)
        {
            behavior = OrganismBehavior::Eat;
            AddEnergy(nearestFood->GetEnergyValue());
            nearestFood->Consume();
            return;
        }

        behavior = OrganismBehavior::Eat;
        MoveTowards(nearestFood->GetPosition(), dt);
        return;
    }

    if (wellFed && nearestPartner)
    {
        behavior = OrganismBehavior::Reproduce;

        float overlapRange = (dna.size + nearestPartner->GetSize()) * 0.8f;
        if (DistanceTo(*nearestPartner) <= overlapRange)
        {
            dna.energy -= 0.02f * dt * 60.0f;
            return;
        }

        MoveTowards(nearestPartner->GetPosition(), dt);
        return;
    }

    if (wellFed && nearestPrey && dna.agression > 0.45f)
    {
        float attackRange = (dna.size + nearestPrey->GetSize()) * 1.2f;
        float d = DistanceTo(*nearestPrey);

        if (d <= attackRange)
        {
            if (CanAttack() && dna.energy > 10.0f)
            {
                behavior = OrganismBehavior::Fight;

                float dmg = 2.0f + dna.size * 0.1f + dna.agression * 3.0f;
                nearestPrey->ApplyDamage(dmg);

                dna.energy -= 1.0f;
                ResetAttackCooldown();

                if (nearestPrey->IsDead())
                    AddEnergy(25.0f);

                return;
            }
        }

        behavior = OrganismBehavior::Chase;
        MoveTowards(nearestPrey->GetPosition(), dt);
        return;
    }

    if (nearestThreat)
    {
        behavior = OrganismBehavior::Flee;
        MoveAwayFrom(nearestThreat->GetPosition(), dt);
        return;
    }

    behavior = OrganismBehavior::Wander;

    wanderTimer -= dt;
    if (wanderTimer <= 0.0f)
    {
        dna.velocity.x = GetRandomFloat(-1.0f, 1.0f);
        dna.velocity.y = GetRandomFloat(-1.0f, 1.0f);
        wanderTimer = GetRandomFloat(0.2f, 0.8f);
    }

    position.x += dna.velocity.x * dna.speed * 20.0f * dt;
    position.y += dna.velocity.y * dna.speed * 20.0f * dt;

    if (position.x < 0)
        position.x = 0;
    if (position.x > screen_width)
        position.x = (float)screen_width;
    if (position.y < 0)
        position.y = 0;
    if (position.y > screen_height)
        position.y = (float)screen_height;

    dna.energy -= 0.02f * dt * 60.0f;
}

void Organism::Draw()
{
    DrawCircleV(position, dna.size, dna.color);

    const char* b = (behavior == OrganismBehavior::Wander)      ? "W"
                    : (behavior == OrganismBehavior::Chase)     ? "C"
                    : (behavior == OrganismBehavior::Flee)      ? "F"
                    : (behavior == OrganismBehavior::Fight)     ? "!"
                    : (behavior == OrganismBehavior::Reproduce) ? "R"
                                                                : "E";

    DrawText(b, (int)position.x, (int)position.y, 10, BLACK);
    DrawText(TextFormat("%.1f", organismOverallRating), (int)position.x, (int)position.y + 10, 10, BLACK);
}
