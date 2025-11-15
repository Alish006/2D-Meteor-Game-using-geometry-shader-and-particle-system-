#include "BulletSystem.h"

BulletSystem::BulletSystem(float rate) : fireRate(rate), timer(0.0f) {
    float vertices[] = {
        -0.01f, -0.02f,
         0.01f, -0.02f,
         0.0f,  0.02f
    };
    vao.Bind();
    vbo = new VBO(vertices, sizeof(vertices));
    vao.LinkAttrib(*vbo, 0, 2, GL_FLOAT, 2 * sizeof(float), (void*)0);
    vao.UnBind();
    vbo->UnBind();
}

BulletSystem::~BulletSystem() { Delete(); }

void BulletSystem::Fire(float x, float y) {
    if (timer <= 0.0f) {
        bullets.push_back({ x, y, 0.02f, 1.0f });
        timer = fireRate;
    }
}

void BulletSystem::Update(float deltaTime) {
    timer -= deltaTime;
    for (auto& b : bullets) {
        b.y += b.speed * deltaTime;
    }
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
        [](Bullet& b) { return b.y > 1.0f; }), bullets.end());
}

void BulletSystem::Draw(Shader& shader) {
    shader.Activate();

    // Set bullet flag to true
    GLint bulletFlag = glGetUniformLocation(shader.ID, "isBullet");
    glUniform1i(bulletFlag, 1);

    vao.Bind();
    for (auto& b : bullets) {
        GLint posLoc = glGetUniformLocation(shader.ID, "position");
        glUniform2f(posLoc, b.x, b.y);
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }
    vao.UnBind();
}

void BulletSystem::Delete() {
    vao.Delete();
    if (vbo) { vbo->Delete(); delete vbo; vbo = nullptr; }
}