#pragma once
#include "raylib.h"
#include <vector>
#include <algorithm>

// ============================================================================
// PARTICLE SYSTEM
// ============================================================================

struct Particle
{
    Vector2 position;
    Vector2 velocity;
    Color color;
    float lifetime;
    float maxLifetime;
    float size;

    void Update(float dt, float gravity = 400.0f)
    {
        position.x += velocity.x * dt;
        position.y += velocity.y * dt;
        velocity.y += gravity * dt;
        lifetime -= dt;
    }

    void Draw() const
    {
        float alpha = (lifetime / maxLifetime) * 255;
        Color c = color;
        c.a = (unsigned char)alpha;
        DrawCircleV(position, size, c);
    }

    bool IsAlive() const { return lifetime > 0; }
};

class ParticleSystem
{
private:
    std::vector<Particle> particles;

public:
    void AddParticle(Vector2 pos, Vector2 vel, Color color, float lifetime, float size)
    {
        Particle p;
        p.position = pos;
        p.velocity = vel;
        p.color = color;
        p.lifetime = lifetime;
        p.maxLifetime = lifetime;
        p.size = size;
        particles.push_back(p);
    }

    void AddExplosion(Vector2 pos, Color color, int count = 20)
    {
        for (int i = 0; i < count; i++)
        {
            float angle = (float)(rand() % 360) * DEG2RAD;
            float speed = 100.0f + (rand() % 200);
            Vector2 vel = {cosf(angle) * speed, sinf(angle) * speed};
            AddParticle(pos, vel, color, 0.5f + (rand() % 100) / 100.0f, 2.0f + (rand() % 3));
        }
    }

    void AddBloodSplatter(Vector2 pos, int count = 15)
    {
        for (int i = 0; i < count; i++)
        {
            float angle = (float)(rand() % 360) * DEG2RAD;
            float speed = 50.0f + (rand() % 150);
            Vector2 vel = {cosf(angle) * speed, sinf(angle) * speed};
            Color bloodColor = {180, 0, 0, 255};
            AddParticle(pos, vel, bloodColor, 0.8f, 3.0f);
        }
    }

    void AddTrail(Vector2 pos, Vector2 velocity, Color color)
    {
        Vector2 vel = {velocity.x * 0.3f, velocity.y * 0.3f};
        AddParticle(pos, vel, color, 0.2f, 2.0f);
    }

    void Update(float dt)
    {
        for (auto &p : particles)
        {
            p.Update(dt);
        }
        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                           [](const Particle &p)
                           { return !p.IsAlive(); }),
            particles.end());
    }

    void Draw() const
    {
        for (const auto &p : particles)
        {
            p.Draw();
        }
    }

    void Clear()
    {
        particles.clear();
    }

    int GetParticleCount() const
    {
        return (int)particles.size();
    }
};
