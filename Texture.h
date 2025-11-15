#ifndef TEXTURE_CLASS_H
#define TEXTURE_CLASS_H

#include <glad/glad.h>
#include "shaderClass.h"
#include<stb/std_image.h>

class Texture
{
public:
    GLuint ID;
    GLenum type;

    // Constructor: image path, texture type (GL_TEXTURE_2D), active slot (GL_TEXTURE0), pixelType (GL_UNSIGNED_BYTE)
    Texture(const char* image, GLenum texType, GLenum slot, GLenum pixelType);

    // set sampler uniform: shader, uniform name, unit index (0 for GL_TEXTURE0)
    void texUnit(Shader& shader, const char* uniform, GLuint unit);

    void Bind();
    void Unbind();
    void Delete();
};

#endif
