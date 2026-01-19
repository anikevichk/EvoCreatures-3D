/*
Author: Katsyaryna Anikevich
Description: Structure of gene, genom
*/
#pragma once

#include "Constants.h"
#include <raylib.h>

#include <variant>
#include <random>
#include <cmath>

struct CircleSpawn { float radius, angleJitter, radiusJitter; };
struct SquareSpawn { float halfSize, jitter; };
using SpawnShape = std::variant<CircleSpawn, SquareSpawn>;

inline float randf(float a, float b) {
    static thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> dist(a, b);
    return dist(rng);
}

inline Vector3 spawnPosition(int i, int n, const SpawnShape& shape, float y = 0.0f) {
    if (n <= 0) return Vector3{0, y, 0};

    return std::visit([&](auto&& s) -> Vector3 {
        using T = std::decay_t<decltype(s)>;

        if constexpr (std::is_same_v<T, CircleSpawn>) {
            const float twoPi = 6.28318530718f;
            float a = twoPi * (float)i / (float)n + randf(-s.angleJitter, s.angleJitter);
            float r = s.radius + randf(-s.radiusJitter, s.radiusJitter);
            return Vector3{ r * std::cos(a), y, r * std::sin(a) };
        } else {
            float x = randf(-s.halfSize, s.halfSize) + randf(-s.jitter, s.jitter);
            float z = randf(-s.halfSize, s.halfSize) + randf(-s.jitter, s.jitter);
            return Vector3{ x, y, z };
        }
    }, shape);
}
