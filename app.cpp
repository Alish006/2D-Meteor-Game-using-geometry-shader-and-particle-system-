#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>

#include "shaderClass.h"
#include "Player.h"
#include "MeteorSystem.h"
#include "BulletSystem.h"
#include "Texture.h"
#include "ParticleSystem.h"

float deltaTime = 0.0f;
float lastFrame = 0.0f; 
bool gameOver = false;
float survivalTime = 0.0f;
int meteorsDestroyed = 0;

// FPS variables
double lastTime = 0.0;
int frameCount = 0;
double currentFPS = 0.0;

const int WIDTH = 800;
const int HEIGHT = 800;

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// =========================
// FIXED FPS FUNCTION
// =========================
void updateFPS() {
    double now = glfwGetTime();
    frameCount++;
    double elapsed = now - lastTime;

    const double interval = 0.5; // update twice per second

    if (elapsed >= interval) {
        currentFPS = frameCount / elapsed;
        frameCount = 0;
        lastTime = now;
    }
}

int main() {
    // Init GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "2D Meteor Game", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // OPTIONAL: disable vsync to measure raw FPS
    // glfwSwapInterval(0);

    gladLoadGL();

    // FPS init
    lastTime = glfwGetTime();
    frameCount = 0;
    currentFPS = 0.0;

    glViewport(0, 0, WIDTH, HEIGHT);
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Shaders
    Shader playerShader("player.vert", "player.frag");
    Shader meteorShader("meteor.vert", "meteor.geom", "meteor.frag");
    Shader particleShader("particle.vert", "particle.geom", "particle.frag");
    Shader bgShader("background.vert", "background.frag");

    // =============================
    // Background quad
    // =============================
    float bgVertices[] = {
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f,
        -1.0f,  1.0f,  0.0f, 1.0f
    };

    unsigned int bgIndices[] = { 0, 1, 2, 2, 3, 0 };

    unsigned int bgVAO, bgVBO, bgEBO;
    glGenVertexArrays(1, &bgVAO);
    glGenBuffers(1, &bgVBO);
    glGenBuffers(1, &bgEBO);

    glBindVertexArray(bgVAO);

    glBindBuffer(GL_ARRAY_BUFFER, bgVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bgVertices), bgVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, bgEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(bgIndices), bgIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    Texture bgTex("background_image.png", GL_TEXTURE_2D, GL_TEXTURE0, GL_UNSIGNED_BYTE);
    bgTex.texUnit(bgShader, "bgTexture", 0);

    // Game Objects
    ParticleSystem* particleSystem = new ParticleSystem();
    Player player;
    MeteorSystem meteorSystem(60, 0.3f, particleSystem);
    BulletSystem bulletSystem(0.25f);

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        updateFPS();
        processInput(window);
        if (gameOver) break;

        // Player update
        player.ProcessInput(window, deltaTime);
        player.Update(deltaTime);

        // Fire bullets
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            bulletSystem.Fire(player.GetX(), player.GetY() + player.GetSize());

        bulletSystem.Update(deltaTime);
        meteorSystem.Update(deltaTime);
        particleSystem->Update(deltaTime);

        // Player collision
        if (meteorSystem.CheckCollision(player.GetX(), player.GetY(), player.GetSize())) {
            for (int i = 0; i < 30; i++)
                particleSystem->Emit(player.GetX(), player.GetY(), player.GetSize() * 2.0f);

            gameOver = true;
            std::cout << "\n=========== GAME OVER ===========\n";
            std::cout << "Meteors Destroyed: " << meteorsDestroyed << "\n";
            std::cout << "Survival Time: " << (int)survivalTime << "\n";
            std::cout << "Average FPS: " << currentFPS / 10 << "\n";
        }

        // Bullet ? meteor collision
        for (auto b = bulletSystem.bullets.begin(); b != bulletSystem.bullets.end();) {
            bool hit = false;

            for (auto m = meteorSystem.meteors.begin(); m != meteorSystem.meteors.end();) {
                float dx = b->x - m->x;
                float dy = b->y - m->y;
                float dist = sqrt(dx * dx + dy * dy);

                if (dist < (b->size + m->size)) {
                    for (int i = 0; i < 20; i++)
                        particleSystem->Emit(m->x, m->y, m->size * 1.5f);

                    m = meteorSystem.meteors.erase(m);
                    hit = true;
                    meteorsDestroyed++;
                }
                else m++;
            }

            if (hit)
                b = bulletSystem.bullets.erase(b);
            else
                b++;
        }

        // ==========================
        //   DESTROYED and FPS
        // ==========================
        std::ostringstream title;
        title << std::fixed << std::setprecision(1);
        title << "2D Meteor Game - Destroyed: " << meteorsDestroyed
            << " - Time: " << (int)survivalTime << "s"
            << " - FPS: " << currentFPS / 10;

        glfwSetWindowTitle(window, title.str().c_str());

        // Rendering
        glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        bgShader.Activate();
        bgTex.Bind();
        glBindVertexArray(bgVAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        meteorSystem.Draw(meteorShader);
        bulletSystem.Draw(playerShader);
        particleSystem->Draw(particleShader);
        player.Draw(playerShader);

        glfwSwapBuffers(window);
        glfwPollEvents();

        survivalTime += deltaTime;
    }

    meteorSystem.Delete();
    bulletSystem.Delete();
    player.Delete();
    particleSystem->Delete();
    delete particleSystem;

    glDeleteVertexArrays(1, &bgVAO);
    glDeleteBuffers(1, &bgVBO);
    glDeleteBuffers(1, &bgEBO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
