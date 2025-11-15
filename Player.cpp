#include "Player.h"

Player::Player() : x(0.0f), y(-0.8f), speed(1.0f), size(0.05f) {
    // Simple triangle vertices (no texture coordinates)
    float vertices[] = {
        -0.05f, -0.05f,  // bottom-left
         0.05f, -0.05f,  // bottom-right
         0.0f,   0.05f   // top-center
    };

    vao.Bind();
    vbo = new VBO(vertices, sizeof(vertices));
    vao.LinkAttrib(*vbo, 0, 2, GL_FLOAT, 2 * sizeof(float), (void*)0);
    vao.UnBind();
    vbo->UnBind();
}

Player::~Player() {
    Delete();
}

void Player::ProcessInput(GLFWwindow* window, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        x -= speed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        x += speed * deltaTime;

    // Keep player within bounds
    if (x < -0.95f) x = -0.95f;
    if (x > 0.95f)  x = 0.95f;
}

void Player::Update(float deltaTime) {}

// In Player.cpp Draw() method:
void Player::Draw(Shader& shader) {
    shader.Activate();

    // Set player color (dark purple galaxy color)
    GLint colorLoc = glGetUniformLocation(shader.ID, "color");
    glUniform3f(colorLoc, 0.4f, 0.2f, 0.6f); // Dark purple galaxy color

    // Set bullet flag to false for player
    GLint bulletFlag = glGetUniformLocation(shader.ID, "isBullet");
    glUniform1i(bulletFlag, 0);

    // Set position uniform
    GLint posLoc = glGetUniformLocation(shader.ID, "position");
    glUniform2f(posLoc, x, y);

    vao.Bind();
    glDrawArrays(GL_TRIANGLES, 0, 3);  // Draw triangle
    vao.UnBind();
}

float Player::GetX() const { return x; }
float Player::GetY() const { return y; }
float Player::GetSize() const { return size; }

void Player::Delete() {
    vao.Delete();
    if (vbo) {
        vbo->Delete();
        delete vbo;
        vbo = nullptr;
    }
}