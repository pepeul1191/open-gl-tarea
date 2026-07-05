#ifndef SPHERE_H
#define SPHERE_H

#include <glad/glad.h>  // ← Cambiar a GLAD
#include <vector>

class Sphere {
public:
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    unsigned int VAO, VBO, EBO;
    
    Sphere(float radius, int sectorCount, int stackCount);
    ~Sphere();
    
    void draw();
    void cleanup();
    
private:
    void buildSphere(float radius, int sectorCount, int stackCount);
    void setupBuffers();
};

#endif // SPHERE_H