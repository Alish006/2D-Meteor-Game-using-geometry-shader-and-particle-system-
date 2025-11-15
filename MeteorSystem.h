#ifndef METEOR_SYSTEM_H
#define METEOR_SYSTEM_H

#include <vector>
#include "VAO.h"
#include "VBO.h"
#include "shaderClass.h"
#include "ParticleSystem.h"

struct Meteor {
    float x, y;
    float size;
    float speed;
    bool justSpawned;  // Flag for spawn effect
};

class MeteorSystem {
public:
    std::vector<Meteor> meteors;
    float spawnTimer;
    float spawnInterval;
    int maxMeteors;

    VAO vao;
    VBO* vbo;
    ParticleSystem* particleSystem;

    MeteorSystem(int maxCount, float interval, ParticleSystem* particleSys);
    ~MeteorSystem();

    void Update(float deltaTime);
    void Draw(Shader& shader);
    void SpawnMeteor();
    bool CheckCollision(float px, float py, float pSize);
    void Delete();
};

#endif