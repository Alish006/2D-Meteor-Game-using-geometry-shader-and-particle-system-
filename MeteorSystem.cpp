#include "MeteorSystem.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>

MeteorSystem::MeteorSystem(int maxCount, float interval, ParticleSystem* particleSys)
    : maxMeteors(maxCount), spawnInterval(interval), spawnTimer(0.0f), particleSystem(particleSys)
{
    float vertices[] = { 0.0f, 0.0f }; // single point
    vao.Bind();
    vbo = new VBO(vertices, sizeof(vertices));
    vao.LinkAttrib(*vbo, 0, 2, GL_FLOAT, 2 * sizeof(float), (void*)0);
    vao.UnBind();
}

MeteorSystem::~MeteorSystem() {
    Delete();
}

void MeteorSystem::SpawnMeteor() {
    if (meteors.size() < maxMeteors) {
        float x = ((float)rand() / RAND_MAX) * 1.8f - 0.9f;
        float y = 0.8f;
        float size = 0.05f + ((float)rand() / RAND_MAX) * 0.08f;
        float speed = 0.9f + ((float)rand() / RAND_MAX) * 0.1f;

        Meteor meteor = { x, y, size, speed, true };  // Set justSpawned to true
        meteors.push_back(meteor);

        // Emit spawn effect particles
        if (particleSystem) {
            particleSystem->EmitSpawnEffect(x, y, size);
        }
    }
}

void MeteorSystem::Update(float deltaTime) {
    spawnTimer += deltaTime;
    if (spawnTimer >= spawnInterval) {
        SpawnMeteor();
        spawnTimer = 0.0f;
    }

    for (auto& meteor : meteors) {
        meteor.y -= meteor.speed * deltaTime;

        // Clear the spawn flag after first update
        if (meteor.justSpawned) {
            meteor.justSpawned = false;
        }

        // Emit trail particles for this meteor (continuous)
        if (particleSystem) {
            particleSystem->Emit(meteor.x, meteor.y, meteor.size);
        }
    }

    meteors.erase(std::remove_if(meteors.begin(), meteors.end(),
        [](Meteor& m) { return m.y < -1.0f; }), meteors.end());
}

bool MeteorSystem::CheckCollision(float px, float py, float pSize) {
    for (auto& m : meteors) {
        float dx = px - m.x;
        float dy = py - m.y;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist < (pSize + m.size))
            return true;
    }
    return false;
}

void MeteorSystem::Delete() {
    vao.Delete();
    if (vbo) {
        vbo->Delete();
        delete vbo;
        vbo = nullptr;
    }
}

void MeteorSystem::Draw(Shader& shader) {
    shader.Activate();
    vao.Bind();

    for (auto& m : meteors) {
        GLint posLoc = glGetUniformLocation(shader.ID, "position");
        GLint sizeLoc = glGetUniformLocation(shader.ID, "pointSize");

        glUniform2f(posLoc, m.x, m.y);
        glUniform1f(sizeLoc, m.size);

        glDrawArrays(GL_POINTS, 0, 1);
    }

    vao.UnBind();
}