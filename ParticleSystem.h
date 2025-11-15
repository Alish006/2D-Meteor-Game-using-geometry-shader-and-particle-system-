#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <vector>
#include "VAO.h"
#include "VBO.h"
#include "shaderClass.h"

struct Particle {
    float x, y;
    float size;
    float life;
    float maxLife;
    float speedX, speedY;
};

class ParticleSystem {
public:
    std::vector<Particle> particles;

    VAO vao;
    VBO* vbo;

    ParticleSystem();
    ~ParticleSystem();

    void Emit(float x, float y, float baseSize);  // For continuous emission
    void EmitSpawnEffect(float x, float y, float baseSize);  // For spawn effects
    void Update(float deltaTime);
    void Draw(Shader& shader);
    void Clear();
    void Delete();
};

#endif