#include <iostream>
#include "Texture.h"


Texture::Texture(const char* image, GLenum texType, GLenum slot, GLenum pixelType)
{
    type = texType;

    int widthImg = 0, heightImg = 0, numColCh = 0;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* bytes = stbi_load(image, &widthImg, &heightImg, &numColCh, 0);
    if (!bytes) {
        std::cout << "Failed to load texture: " << image << std::endl;
        return;
    }

    GLenum internalFormat = (numColCh == 4) ? GL_RGBA : GL_RGB;
    GLenum dataFormat = (numColCh == 4) ? GL_RGBA : GL_RGB;

    glGenTextures(1, &ID);
    glActiveTexture(slot);       // e.g. GL_TEXTURE0
    glBindTexture(texType, ID);

    // Avoid row-alignment issues (prevents horizontal stripes when width % 4 != 0)
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // filtering that looks good for background images
    glTexParameteri(texType, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(texType, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // wrapping
    glTexParameteri(texType, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(texType, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Upload with detected formats
    glTexImage2D(texType, 0, internalFormat, widthImg, heightImg, 0, dataFormat, pixelType, bytes);
    glGenerateMipmap(texType);

    stbi_image_free(bytes);
    glBindTexture(texType, 0);

    // Restore default alignment (optional)
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
}

void Texture::texUnit(Shader& shader, const char* uniform, GLuint unit)
{
    GLuint texUni = glGetUniformLocation(shader.ID, uniform);
    shader.Activate(); // ensure shader active
    glUniform1i(texUni, unit);
}

void Texture::Bind()
{
    glBindTexture(type, ID);
}

void Texture::Unbind()
{
    glBindTexture(type, 0);
}

void Texture::Delete()
{
    glDeleteTextures(1, &ID);
}
