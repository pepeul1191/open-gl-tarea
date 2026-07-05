#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <string>
#include <glad/glad.h>

class TextureLoader {
public:
    static unsigned int loadEquirectangularCubemap(const std::string& imagePath);
    static unsigned int createProceduralCubemap();
    static unsigned int loadShader(const char* vertexSource, const char* fragmentSource);
};

#endif