#pragma once

class Creature {
public:
    explicit Creature(const Genome& genome);
    void update(float dt);
    float fitness() const;
};
