// OpenGL program: Cube + Pyramid with colored faces, Sphere with Cubemap Texture
// Dependencies: GLAD, GLFW, GLM

#ifndef GLAD_GL_IMPLEMENTATION
    #define GLAD_GL_IMPLEMENTATION
    #include <glad/glad.h>
#endif
#ifndef GLFW_INCLUDE_NONE
    #define GLFW_INCLUDE_NONE
    #include <GLFW/glfw3.h>
#endif

#include "TextureLoader.h"

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>

#include "Sphere.h"

// ─── Window ────────────────────────────────────────────────────────────────
static int   WIN_W = 1024, WIN_H = 768;
static float rotX = 25.0f, rotY = -35.0f;
static bool  mouseDown = false;
static double lastX, lastY;

// ─── Función para leer archivos ───────────────────────────────────────────
static std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// ─── Shader helpers ────────────────────────────────────────────────────────
static GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok; 
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512]; 
        glGetShaderInfoLog(s, 512, nullptr, log);
        std::cerr << "Shader error: " << log << "\n";
    }
    return s;
}

static GLuint makeProgram(const std::string& vertSrc, const std::string& fragSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertSrc.c_str());
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragSrc.c_str());
    GLuint p  = glCreateProgram();
    glAttachShader(p, vs); 
    glAttachShader(p, fs);
    glLinkProgram(p);
    
    GLint ok;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(p, 512, nullptr, log);
        std::cerr << "Program link error: " << log << "\n";
    }
    
    glDeleteShader(vs); 
    glDeleteShader(fs);
    return p;
}

// ─── Mesh ──────────────────────────────────────────────────────────────────
struct Mesh {
    GLuint vao, vbo, ebo;
    GLsizei triCount;
    GLuint  lineVao, lineVbo, lineEbo;
    GLsizei lineCount;
    GLuint  ptVao, ptVbo;
    GLsizei ptCount;
};

static Mesh uploadMesh(
    const std::vector<float>&        verts,
    const std::vector<unsigned int>& triIdx,
    const std::vector<unsigned int>& lineIdx,
    const std::vector<float>&        ptVerts)
{
    Mesh m{};

    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size()*4, verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, triIdx.size()*4, triIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)(3*4));
    glEnableVertexAttribArray(1);
    m.triCount = (GLsizei)triIdx.size();

    glGenVertexArrays(1, &m.lineVao);
    glGenBuffers(1, &m.lineEbo);
    glBindVertexArray(m.lineVao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.lineEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, lineIdx.size()*4, lineIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)(3*4));
    glEnableVertexAttribArray(1);
    m.lineCount = (GLsizei)lineIdx.size();

    glGenVertexArrays(1, &m.ptVao);
    glGenBuffers(1, &m.ptVbo);
    glBindVertexArray(m.ptVao);
    glBindBuffer(GL_ARRAY_BUFFER, m.ptVbo);
    glBufferData(GL_ARRAY_BUFFER, ptVerts.size()*4, ptVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)(3*4));
    glEnableVertexAttribArray(1);
    m.ptCount = (GLsizei)(ptVerts.size()/6);

    glBindVertexArray(0);
    return m;
}

static void drawMesh(const Mesh& m) {
    glDepthFunc(GL_LESS);
    glBindVertexArray(m.vao);
    glDrawElements(GL_TRIANGLES, m.triCount, GL_UNSIGNED_INT, 0);

    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f);
    glLineWidth(2.0f);
    glBindVertexArray(m.lineVao);
    glDrawElements(GL_LINES, m.lineCount, GL_UNSIGNED_INT, 0);
    glDisable(GL_POLYGON_OFFSET_LINE);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glDepthFunc(GL_LEQUAL);
    glBindVertexArray(m.ptVao);
    glDrawArrays(GL_POINTS, 0, m.ptCount);
    glDepthFunc(GL_LESS);

    glBindVertexArray(0);
}

// ─── Geometry builders ─────────────────────────────────────────────────────
static void addWhite(std::vector<float>& v, float x, float y, float z) {
    v.insert(v.end(), {x, y, z, 1,1,1});
}

static Mesh buildCube() {
    const float H = 0.4f;
    float px[8][3] = {
        {-H,-H,-H}, { H,-H,-H}, { H, H,-H}, {-H, H,-H},
        {-H,-H, H}, { H,-H, H}, { H, H, H}, {-H, H, H},
    };

    struct Face { int i[4]; float r,g,b; };
    Face faces[6] = {
        {{4,5,6,7},  1.0f,0.2f,0.2f},
        {{1,0,3,2},  0.2f,0.8f,0.3f},
        {{5,1,2,6},  0.3f,0.4f,1.0f},
        {{0,4,7,3},  1.0f,0.9f,0.2f},
        {{7,6,2,3},  0.9f,0.3f,0.9f},
        {{0,1,5,4},  0.2f,0.9f,0.9f},
    };

    std::vector<float>        verts;
    std::vector<unsigned int> triIdx, lineIdx;

    for (int f = 0; f < 6; f++) {
        unsigned int base = f * 4;
        for (int v = 0; v < 4; v++) {
            int p = faces[f].i[v];
            verts.insert(verts.end(), {
                px[p][0], px[p][1], px[p][2],
                faces[f].r, faces[f].g, faces[f].b
            });
        }
        triIdx.insert(triIdx.end(), {base,base+1,base+2, base,base+2,base+3});
        lineIdx.insert(lineIdx.end(), {
            base,base+1, base+1,base+2, base+2,base+3, base+3,base
        });
    }

    std::vector<float> grayVerts;
    for (size_t i = 0; i < verts.size(); i += 6) {
        grayVerts.insert(grayVerts.end(), {
            verts[i], verts[i+1], verts[i+2],
            0.55f, 0.55f, 0.55f
        });
    }

    std::vector<float> ptVerts;
    for (int i = 0; i < 8; i++)
        addWhite(ptVerts, px[i][0], px[i][1], px[i][2]);

    Mesh m{};
    glGenVertexArrays(1, &m.vao); glGenBuffers(1, &m.vbo); glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size()*4, verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, triIdx.size()*4, triIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);      glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4));  glEnableVertexAttribArray(1);
    m.triCount = (GLsizei)triIdx.size();

    GLuint grayVbo;
    glGenVertexArrays(1, &m.lineVao); glGenBuffers(1, &grayVbo); glGenBuffers(1, &m.lineEbo);
    glBindVertexArray(m.lineVao);
    glBindBuffer(GL_ARRAY_BUFFER, grayVbo);
    glBufferData(GL_ARRAY_BUFFER, grayVerts.size()*4, grayVerts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.lineEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, lineIdx.size()*4, lineIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);      glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4));  glEnableVertexAttribArray(1);
    m.lineCount = (GLsizei)lineIdx.size();

    glGenVertexArrays(1, &m.ptVao); glGenBuffers(1, &m.ptVbo);
    glBindVertexArray(m.ptVao);
    glBindBuffer(GL_ARRAY_BUFFER, m.ptVbo);
    glBufferData(GL_ARRAY_BUFFER, ptVerts.size()*4, ptVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);      glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4));  glEnableVertexAttribArray(1);
    m.ptCount = (GLsizei)(ptVerts.size()/6);

    glBindVertexArray(0);
    return m;
}

static Mesh buildPyramid() {
    const float H = 0.4f;
    float B[4][3] = {
        {-H, 0,-H}, { H, 0,-H}, { H, 0, H}, {-H, 0, H}
    };
    float A[3] = {0, H*2, 0};

    struct TriFace { float v[3][3]; float r,g,b; };
    std::vector<TriFace> tfaces;

    tfaces.push_back({ {{B[0][0],B[0][1],B[0][2]},{B[1][0],B[1][1],B[1][2]},{B[2][0],B[2][1],B[2][2]}}, 0.2f,0.9f,0.9f });
    tfaces.push_back({ {{B[0][0],B[0][1],B[0][2]},{B[2][0],B[2][1],B[2][2]},{B[3][0],B[3][1],B[3][2]}}, 0.2f,0.9f,0.9f });

    struct SideFace { int b0,b1; float r,g,b; };
    SideFace sides[4] = {
        {3,2, 1.0f,0.2f,0.2f},
        {2,1, 0.3f,0.4f,1.0f},
        {1,0, 0.2f,0.8f,0.3f},
        {0,3, 1.0f,0.9f,0.2f},
    };
    for (auto& s : sides) {
        tfaces.push_back({
            {{B[s.b0][0],B[s.b0][1],B[s.b0][2]},
             {B[s.b1][0],B[s.b1][1],B[s.b1][2]},
             {A[0],A[1],A[2]}},
            s.r, s.g, s.b
        });
    }

    std::vector<float>        verts, grayVerts;
    std::vector<unsigned int> triIdx, lineIdx;

    for (size_t f = 0; f < tfaces.size(); f++) {
        unsigned int base = (unsigned int)(f * 3);
        for (int v = 0; v < 3; v++) {
            verts.insert(verts.end(), {
                tfaces[f].v[v][0], tfaces[f].v[v][1], tfaces[f].v[v][2],
                tfaces[f].r, tfaces[f].g, tfaces[f].b
            });
            grayVerts.insert(grayVerts.end(), {
                tfaces[f].v[v][0], tfaces[f].v[v][1], tfaces[f].v[v][2],
                0.55f, 0.55f, 0.55f
            });
        }
        triIdx.insert(triIdx.end(), {base, base+1, base+2});
        lineIdx.insert(lineIdx.end(), {base,base+1, base+1,base+2, base+2,base});
    }

    std::vector<float> ptVerts;
    for (int i = 0; i < 4; i++) addWhite(ptVerts, B[i][0], B[i][1], B[i][2]);
    addWhite(ptVerts, A[0], A[1], A[2]);

    Mesh m{};
    glGenVertexArrays(1,&m.vao); glGenBuffers(1,&m.vbo); glGenBuffers(1,&m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER,m.vbo);
    glBufferData(GL_ARRAY_BUFFER,verts.size()*4,verts.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,triIdx.size()*4,triIdx.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);     glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4)); glEnableVertexAttribArray(1);
    m.triCount=(GLsizei)triIdx.size();

    GLuint gVbo;
    glGenVertexArrays(1,&m.lineVao); glGenBuffers(1,&gVbo); glGenBuffers(1,&m.lineEbo);
    glBindVertexArray(m.lineVao);
    glBindBuffer(GL_ARRAY_BUFFER,gVbo);
    glBufferData(GL_ARRAY_BUFFER,grayVerts.size()*4,grayVerts.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m.lineEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,lineIdx.size()*4,lineIdx.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);     glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4)); glEnableVertexAttribArray(1);
    m.lineCount=(GLsizei)lineIdx.size();

    glGenVertexArrays(1,&m.ptVao); glGenBuffers(1,&m.ptVbo);
    glBindVertexArray(m.ptVao);
    glBindBuffer(GL_ARRAY_BUFFER,m.ptVbo);
    glBufferData(GL_ARRAY_BUFFER,ptVerts.size()*4,ptVerts.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);     glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4)); glEnableVertexAttribArray(1);
    m.ptCount=(GLsizei)(ptVerts.size()/6);

    glBindVertexArray(0);
    return m;
}

// ─── Callbacks ─────────────────────────────────────────────────────────────
static void framebufferCB(GLFWwindow*, int w, int h){
    WIN_W=w; WIN_H=h; glViewport(0,0,w,h);
}
static void keyCB(GLFWwindow* win, int key, int, int action, int){
    if(key==GLFW_KEY_ESCAPE && action==GLFW_PRESS)
        glfwSetWindowShouldClose(win,true);
}
static void mouseButtonCB(GLFWwindow* win, int btn, int action, int){
    if(btn==GLFW_MOUSE_BUTTON_LEFT){
        mouseDown = (action==GLFW_PRESS);
        if(mouseDown) glfwGetCursorPos(win,&lastX,&lastY);
    }
}
static void cursorPosCB(GLFWwindow*, double x, double y){
    if(!mouseDown) return;
    rotY += (float)(x - lastX) * 0.5f;
    rotX += (float)(y - lastY) * 0.5f;
    lastX=x; lastY=y;
}
static void scrollCB(GLFWwindow*, double, double dy){
    (void)dy;
}

// ─── Main ──────────────────────────────────────────────────────────────────
int main()
{
    if(!glfwInit()){ std::cerr<<"GLFW init failed\n"; return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES,4);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,GL_TRUE);
#endif

    GLFWwindow* win = glfwCreateWindow(WIN_W, WIN_H,
        "Cube, Pyramid & Sphere — Sphere with Cubemap", nullptr, nullptr);
    if(!win){ std::cerr<<"Window creation failed\n"; glfwTerminate(); return -1; }

    glfwMakeContextCurrent(win);
    glfwSetFramebufferSizeCallback(win, framebufferCB);
    glfwSetKeyCallback(win, keyCB);
    glfwSetMouseButtonCallback(win, mouseButtonCB);
    glfwSetCursorPosCallback(win, cursorPosCB);
    glfwSetScrollCallback(win, scrollCB);

    if(!gladLoadGL()){
        std::cerr<<"GLAD init failed\n"; return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glPointSize(8.0f);

    // ================================================
    // CARGAR SHADERS DESDE ARCHIVOS
    // ================================================
    std::cout << "\n=== Loading shaders ===" << std::endl;
    std::string vertSrc = readFile("shaders/light.vert.glsl");
    std::string fragSrc = readFile("shaders/light.frag.glsl");
    
    if (vertSrc.empty() || fragSrc.empty()) {
        std::cerr << "Failed to load shader files" << std::endl;
        return -1;
    }

    GLuint prog = makeProgram(vertSrc, fragSrc);
    if (!prog) {
        std::cerr << "Failed to create shader program" << std::endl;
        return -1;
    }
    std::cout << "✓ Shader program created successfully" << std::endl;

    // Obtener ubicaciones de uniformes
    GLint modelviewLoc = glGetUniformLocation(prog, "modelview");
    GLint projLoc = glGetUniformLocation(prog, "projection");
    GLint istexLoc = glGetUniformLocation(prog, "istex");
    GLint islightLoc = glGetUniformLocation(prog, "islight");
    GLint colorLoc = glGetUniformLocation(prog, "color");
    GLint texLoc = glGetUniformLocation(prog, "tex");
    GLint skyboxLoc = glGetUniformLocation(prog, "skybox");
    GLint useCubemapLoc = glGetUniformLocation(prog, "useCubemap");
    
    // Luces
    GLint light0dirnLoc = glGetUniformLocation(prog, "light0dirn");
    GLint light0colorLoc = glGetUniformLocation(prog, "light0color");
    GLint light1posnLoc = glGetUniformLocation(prog, "light1posn");
    GLint light1colorLoc = glGetUniformLocation(prog, "light1color");
    GLint ambientLoc = glGetUniformLocation(prog, "ambient");
    GLint diffuseLoc = glGetUniformLocation(prog, "diffuse");
    GLint specularLoc = glGetUniformLocation(prog, "specular");
    GLint shininessLoc = glGetUniformLocation(prog, "shininess");

    // ================================================
    // CREAR FIGURAS
    // ================================================
    Mesh cube    = buildCube();
    Mesh pyramid = buildPyramid();
    Sphere sphere(0.6f, 32, 32);

    // ================================================
    // CARGAR TEXTURA DE CUBEMAP
    // ================================================
    std::cout << "\n=== Loading cubemap texture ===" << std::endl;
    std::string imagePath = "images/skybox.png";
    unsigned int cubemapTexture = TextureLoader::loadEquirectangularCubemap(imagePath);
    
    if (cubemapTexture == 0) {
        std::cout << "\nUsing procedural texture as fallback..." << std::endl;
        cubemapTexture = TextureLoader::createProceduralCubemap();
        std::cout << "✓ Procedural texture created successfully" << std::endl;
    } else {
        std::cout << "✓ Cubemap texture created successfully" << std::endl;
    }

    // ================================================
    // CONFIGURAR LUCES
    // ================================================
    glm::vec3 light0dirn = glm::vec3(0.0f, 0.0f, 1.0f);
    glm::vec4 light0color = glm::vec4(1.0f, 0.8f, 0.6f, 1.0f);
    glm::vec4 light1posn = glm::vec4(2.0f, 2.0f, 2.0f, 1.0f);
    glm::vec4 light1color = glm::vec4(0.6f, 0.8f, 1.0f, 1.0f);
    glm::vec4 ambient = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);
    glm::vec4 diffuse = glm::vec4(0.8f, 0.8f, 0.8f, 1.0f);
    glm::vec4 specular = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
    float shininess = 16.0f;

    // ================================================
    // MATRIZ DE PROYECCIÓN
    // ================================================
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 
                                            (float)WIN_W / (float)WIN_H, 
                                            0.1f, 100.0f);

    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);

    std::cout << "\n=== Controls ===" << std::endl;
    std::cout << "→ Drag mouse to rotate" << std::endl;
    std::cout << "→ ESC to exit" << std::endl;
    std::cout << "================\n" << std::endl;

    // ================================================
    // LOOP PRINCIPAL
    // ================================================
    while(!glfwWindowShouldClose(win))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(prog);

        // Matriz de vista
        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 1.5f, 4.0f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        glm::mat4 rot = glm::rotate(glm::mat4(1.0f), glm::radians(rotX), glm::vec3(1.0f, 0.0f, 0.0f));
        rot = glm::rotate(rot, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));

        // Uniformes globales
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glUniform1i(islightLoc, 1);
        glUniform1i(texLoc, 0);
        glUniform1i(skyboxLoc, 1);

        // Luces
        glUniform3fv(light0dirnLoc, 1, &light0dirn[0]);
        glUniform4fv(light0colorLoc, 1, &light0color[0]);
        glUniform4fv(light1posnLoc, 1, &light1posn[0]);
        glUniform4fv(light1colorLoc, 1, &light1color[0]);
        glUniform4fv(ambientLoc, 1, &ambient[0]);
        glUniform4fv(diffuseLoc, 1, &diffuse[0]);
        glUniform4fv(specularLoc, 1, &specular[0]);
        glUniform1f(shininessLoc, shininess);

        // Activar cubemap en unidad 1
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);

        // ================================================
        // ── PYRAMID (left, color) ──────────────────────
        // ================================================
        glm::mat4 modelPyr = glm::translate(rot, glm::vec3(-1.2f, -0.4f, 0.0f));
        glm::mat4 modelviewPyr = view * modelPyr;
        glUniformMatrix4fv(modelviewLoc, 1, GL_FALSE, glm::value_ptr(modelviewPyr));
        glUniform1i(istexLoc, 0);
        glUniform1i(useCubemapLoc, 0);  // SIN CUBEMAP
        glUniform3fv(colorLoc, 1, &glm::vec3(1.0f, 0.2f, 0.2f)[0]); // Rojo
        drawMesh(pyramid);

        // ================================================
        // ── CUBE (center, color) ───────────────────────
        // ================================================
        glm::mat4 modelCube = glm::translate(rot, glm::vec3(0.0f, 0.0f, 0.0f));
        glm::mat4 modelviewCube = view * modelCube;
        glUniformMatrix4fv(modelviewLoc, 1, GL_FALSE, glm::value_ptr(modelviewCube));
        glUniform1i(istexLoc, 0);
        glUniform1i(useCubemapLoc, 0);  // SIN CUBEMAP
        glUniform3fv(colorLoc, 1, &glm::vec3(0.3f, 0.4f, 1.0f)[0]); // Azul
        drawMesh(cube);

        // ================================================
        // ── SPHERE (right, with CUBEMAP) ───────────────
        // ================================================
        glm::mat4 modelSphere = glm::translate(rot, glm::vec3(1.2f, 0.0f, 0.0f));
        glm::mat4 modelviewSphere = view * modelSphere;
        glUniformMatrix4fv(modelviewLoc, 1, GL_FALSE, glm::value_ptr(modelviewSphere));
        glUniform1i(istexLoc, 0);
        glUniform1i(useCubemapLoc, 1);  // ← SOLO LA ESFERA USA CUBEMAP
        glUniform3fv(colorLoc, 1, &glm::vec3(1.0f, 1.0f, 1.0f)[0]);
        sphere.draw();

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    // ================================================
    // LIMPIAR RECURSOS
    // ================================================
    sphere.cleanup();
    glDeleteProgram(prog);
    glDeleteTextures(1, &cubemapTexture);

    glfwTerminate();
    return 0;
}