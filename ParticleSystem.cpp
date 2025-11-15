#include "ParticleSystem.h"
#include <cstdlib>
#include <cmath>

ParticleSystem::ParticleSystem() {
    float vertices[] = { 0.0f, 0.0f }; // single point
    vao.Bind();
    vbo = new VBO(vertices, sizeof(vertices));
    vao.LinkAttrib(*vbo, 0, 2, GL_FLOAT, 2 * sizeof(float), (void*)0);
    vao.UnBind();
}

ParticleSystem::~ParticleSystem() {
    Delete();
}

void ParticleSystem::Emit(float x, float y, float baseSize) {
    // Emit 2-4 particles per call (for trails)
    int particlesToEmit = 2 + rand() % 3;

    for (int i = 0; i < particlesToEmit; i++) {
        if (particles.size() < 200) { // Global particle limit
            Particle p;
            p.x = x + ((float)rand() / RAND_MAX - 0.5f) * baseSize * 0.3f;
            p.y = y + ((float)rand() / RAND_MAX - 0.5f) * baseSize * 0.3f;
            p.size = baseSize * (0.08f + (float)rand() / RAND_MAX * 0.15f);
            p.life = 1.0f;
            p.maxLife = 0.4f + (float)rand() / RAND_MAX * 0.8f;

            // Particles drift backward and slightly randomly
            p.speedX = ((float)rand() / RAND_MAX - 0.5f) * 0.4f;
            p.speedY = -0.3f + ((float)rand() / RAND_MAX - 0.5f) * 0.2f;

            particles.push_back(p);
        }
    }
}

void ParticleSystem::EmitSpawnEffect(float x, float y, float baseSize) {
    // Emit a burst of particles for spawn effect (more particles, different behavior)
    int particlesToEmit = 15 + rand() % 10; // More particles for spawn effect

    for (int i = 0; i < particlesToEmit; i++) {
        if (particles.size() < 200) {
            Particle p;

            // Spawn particles in a circular pattern around the meteor
            float angle = (float)rand() / RAND_MAX * 6.28318530718f; // 0 to 2PI
            float distance = ((float)rand() / RAND_MAX) * baseSize * 1.5f;

            p.x = x + cos(angle) * distance;
            p.y = y + sin(angle) * distance;
            p.size = baseSize * (0.1f + (float)rand() / RAND_MAX * 0.2f);
            p.life = 1.0f;
            p.maxLife = 0.8f + (float)rand() / RAND_MAX * 0.8f; // Longer life for spawn effect

            // Particles explode outward from spawn point
            float speed = 0.5f + (float)rand() / RAND_MAX * 0.8f;
            p.speedX = cos(angle) * speed;
            p.speedY = sin(angle) * speed;

            particles.push_back(p);
        }
    }
}

void ParticleSystem::Update(float deltaTime) {
    for (auto it = particles.begin(); it != particles.end(); ) {
        it->x += it->speedX * deltaTime;
        it->y += it->speedY * deltaTime;
        it->life -= deltaTime / it->maxLife;

        // Apply slight gravity to particles (only for trail particles)
        // Spawn effect particles don't get gravity for more explosive feel
        if (it->maxLife < 1.2f) { // Trail particles have shorter maxLife
            it->speedY -= 0.5f * deltaTime;
        }

        // Remove dead particles
        if (it->life <= 0.0f) {
            it = particles.erase(it);
        }
        else {
            ++it;
        }
    }
}

void ParticleSystem::Draw(Shader& shader) {
    shader.Activate();
    vao.Bind();

    for (auto& particle : particles) {
        GLint posLoc = glGetUniformLocation(shader.ID, "position");
        GLint sizeLoc = glGetUniformLocation(shader.ID, "pointSize");
        GLint lifeLoc = glGetUniformLocation(shader.ID, "life");

        glUniform2f(posLoc, particle.x, particle.y);
        glUniform1f(sizeLoc, particle.size);
        glUniform1f(lifeLoc, particle.life);

        glDrawArrays(GL_POINTS, 0, 1);
    }

    vao.UnBind();
}

void ParticleSystem::Clear() {
    particles.clear();
}

void ParticleSystem::Delete() {
    vao.Delete();
    if (vbo) {
        vbo->Delete();
        delete vbo;
        vbo = nullptr;
    }
}