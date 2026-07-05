// shaders/light.vert.glsl

#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoords;

out vec4 myvertex;
out vec3 mynormal;
out vec2 texcoord;
out vec3 TexCoords;  // Para la textura de cubemap

uniform mat4 projection;
uniform mat4 modelview;
uniform int istex;
uniform int useCubemap;  // Nuevo: 1 = usar cubemap, 0 = usar textura 2D

void main() 
{
    gl_Position = projection * modelview * vec4(position, 1.0f);
    mynormal = mat3(transpose(inverse(modelview))) * normal;
    myvertex = modelview * vec4(position, 1.0f);
    
    // Para textura 2D normal
    texcoord = vec2(0.0, 0.0);
    if (istex != 0) {
        texcoord = texCoords;
    }
    
    // Para cubemap (usamos la posición como coordenada)
    TexCoords = position;
}