#ifndef PLAYER_H
#define PLAYER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "VAO.h"
#include "VBO.h"
#include "shaderClass.h"

class Player {
private:
    float x, y;
    float speed;
    float size;

public:
    VAO vao;
    VBO* vbo;

    Player();
    ~Player();

    void ProcessInput(GLFWwindow* window, float deltaTime);
    void Update(float deltaTime);
    void Draw(Shader& shader);
    void Delete();

    float GetX() const;
    float GetY() const;
    float GetSize() const;
};

#endif