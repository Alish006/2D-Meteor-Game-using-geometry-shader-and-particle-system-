#ifndef BULLET_SYSTEM_H
#define BULLET_SYSTEM_H

#include <vector>
#include "VAO.h"
#include "VBO.h"
#include "shaderClass.h"

struct Bullet {
    float x, y;
    float size;
    float speed;
};

class BulletSystem {
public:
    std::vector<Bullet> bullets;
    float fireRate;
    float timer;

    VAO vao;
    VBO* vbo;

    BulletSystem(float rate);
    ~BulletSystem();

    void Fire(float x, float y);
    void Update(float deltaTime);
    void Draw(Shader& shader);
    void Delete();
};

#endif
