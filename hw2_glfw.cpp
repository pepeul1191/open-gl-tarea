// OpenGL program: Cube + Pyramid with colored faces, white vertices, gray edges
// Dependencies: GLAD, GLFW, GLM
// Compile example (Linux):
//   g++ main.cpp -o demo -lglfw -lGL -ldl -I./include
// Compile example (Windows/MSVC): link against glfw3.lib, opengl32.lib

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

#include "Sphere.h"

// ─── Window ────────────────────────────────────────────────────────────────
static int   WIN_W = 900, WIN_H = 600;
static float rotX = 25.0f, rotY = -35.0f;   // camera angles (degrees)
static bool  mouseDown = false;
static double lastX, lastY;

// ─── Shader sources ────────────────────────────────────────────────────────
static const char* VS = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
uniform mat4 MVP;
out vec3 vColor;
void main() {
    gl_Position = MVP * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

static const char* FS = R"(
#version 330 core
in  vec3 vColor;
out vec4 fragColor;
void main() {
    fragColor = vec4(vColor, 1.0);
}
)";

// ─── Shader helpers ────────────────────────────────────────────────────────
static GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512]; glGetShaderInfoLog(s, 512, nullptr, log);
        std::cerr << "Shader error: " << log << "\n";
    }
    return s;
}
static GLuint makeProgram() {
    GLuint vs = compileShader(GL_VERTEX_SHADER,   VS);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, FS);
    GLuint p  = glCreateProgram();
    glAttachShader(p, vs); glAttachShader(p, fs);
    glLinkProgram(p);
    glDeleteShader(vs); glDeleteShader(fs);
    return p;
}

// ─── Mesh ──────────────────────────────────────────────────────────────────
struct Mesh {
    GLuint vao, vbo, ebo;
    GLsizei triCount;   // number of triangle indices
    GLuint  lineVao, lineVbo, lineEbo;
    GLsizei lineCount;  // number of line indices
    GLuint  ptVao, ptVbo;
    GLsizei ptCount;    // number of point vertices
};

static Mesh uploadMesh(
    const std::vector<float>&        verts,   // pos(3)+col(3) interleaved
    const std::vector<unsigned int>& triIdx,
    const std::vector<unsigned int>& lineIdx,
    const std::vector<float>&        ptVerts) // white vertices: pos(3)+col(3)
{
    Mesh m{};

    // --- triangles ---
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

    // --- lines (same vbo, different ebo) ---
    glGenVertexArrays(1, &m.lineVao);
    glGenBuffers(1, &m.lineEbo);
    glBindVertexArray(m.lineVao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);          // reuse same vertex data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.lineEbo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, lineIdx.size()*4, lineIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*4, (void*)(3*4));
    glEnableVertexAttribArray(1);
    m.lineCount = (GLsizei)lineIdx.size();

    // --- points (separate white vertices) ---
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
    // filled faces
    glDepthFunc(GL_LESS);
    glBindVertexArray(m.vao);
    glDrawElements(GL_TRIANGLES, m.triCount, GL_UNSIGNED_INT, 0);

    // gray edges on top (slight depth offset so they don't z-fight)
    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f);
    glLineWidth(2.0f);
    glBindVertexArray(m.lineVao);
    glDrawElements(GL_LINES, m.lineCount, GL_UNSIGNED_INT, 0);
    glDisable(GL_POLYGON_OFFSET_LINE);

    // white vertices on top
    glEnable(GL_PROGRAM_POINT_SIZE);
    glDepthFunc(GL_LEQUAL);
    glBindVertexArray(m.ptVao);
    glDrawArrays(GL_POINTS, 0, m.ptCount);
    glDepthFunc(GL_LESS);

    glBindVertexArray(0);
}

// ─── Geometry builders ─────────────────────────────────────────────────────

// Helper: white point entry
static void addWhite(std::vector<float>& v, float x, float y, float z) {
    v.insert(v.end(), {x, y, z, 1,1,1});
}

// ── CUBE ───────────────────────────────────────────────────────────────────
//
//  7 ── 6       Face colors:
//  |    |       +Z front  = red
//  4 ── 5       -Z back   = green
//  |    |       +X right  = blue
//  0 ── 1       -X left   = yellow
//  7 ── 6       +Y top    = magenta
//  3 ── 2       -Y bottom = cyan
//
static Mesh buildCube() {
    const float H = 0.4f;  // half-size

    // 8 unique positions
    float px[8][3] = {
        {-H,-H,-H}, { H,-H,-H}, { H, H,-H}, {-H, H,-H},  // 0-3 back ring
        {-H,-H, H}, { H,-H, H}, { H, H, H}, {-H, H, H},  // 4-7 front ring
    };

    // face definitions: 4 corner indices + RGB color
    struct Face { int i[4]; float r,g,b; };
    Face faces[6] = {
        {{4,5,6,7},  1.0f,0.2f,0.2f},  // front  +Z  red
        {{1,0,3,2},  0.2f,0.8f,0.3f},  // back   -Z  green
        {{5,1,2,6},  0.3f,0.4f,1.0f},  // right  +X  blue
        {{0,4,7,3},  1.0f,0.9f,0.2f},  // left   -X  yellow
        {{7,6,2,3},  0.9f,0.3f,0.9f},  // top    +Y  magenta
        {{0,1,5,4},  0.2f,0.9f,0.9f},  // bottom -Y  cyan
    };

    // Each face needs 4 unique vertices (different color per face)
    // So 6 faces × 4 verts = 24 verts total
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
        // two triangles per face
        triIdx.insert(triIdx.end(), {base,base+1,base+2, base,base+2,base+3});
        // four edges per face (gray replaces face color at draw — we override
        // color by adding gray-colored duplicate vertices for lines)
        lineIdx.insert(lineIdx.end(), {
            base,base+1, base+1,base+2, base+2,base+3, base+3,base
        });
    }

    // Override line vertex colors to gray in verts by duplicating into a
    // separate gray-tinted copy — simplest: just set gray color in the line VAO
    // Actually: we reuse the same VBO but the face colors will show on lines too.
    // To get GRAY lines: we upload a separate verts array with gray color for lines.
    std::vector<float> grayVerts;
    for (size_t i = 0; i < verts.size(); i += 6) {
        grayVerts.insert(grayVerts.end(), {
            verts[i], verts[i+1], verts[i+2],
            0.55f, 0.55f, 0.55f   // gray
        });
    }

    // White points at the 8 unique corners
    std::vector<float> ptVerts;
    for (int i = 0; i < 8; i++)
        addWhite(ptVerts, px[i][0], px[i][1], px[i][2]);

    // Upload: for lines we need gray verts → build a mesh manually
    Mesh m{};

    // --- triangles ---
    glGenVertexArrays(1, &m.vao); glGenBuffers(1, &m.vbo); glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size()*4, verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, triIdx.size()*4, triIdx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);      glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4));  glEnableVertexAttribArray(1);
    m.triCount = (GLsizei)triIdx.size();

    // --- lines (gray vbo) ---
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

    // --- white points ---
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

// ── PYRAMID ────────────────────────────────────────────────────────────────
//
//  Square base on Y=0, apex at Y=H*2
//  Base corners: B0(-H,0,-H) B1(H,0,-H) B2(H,0,H) B3(-H,0,H)
//  Apex: A(0, H*2, 0)
//
//  Face colors:
//  base   = cyan
//  front  = red      (B3-B2-A)
//  right  = blue     (B2-B1-A)
//  back   = green    (B1-B0-A)
//  left   = yellow   (B0-B3-A)
//
static Mesh buildPyramid() {
    const float H = 0.4f;
    float B[4][3] = {
        {-H, 0,-H}, { H, 0,-H}, { H, 0, H}, {-H, 0, H}
    };
    float A[3] = {0, H*2, 0};

    struct TriFace { float v[3][3]; float r,g,b; };
    std::vector<TriFace> tfaces;

    // Base (2 triangles, split as quad B0-B1-B2-B3)
    tfaces.push_back({ {{B[0][0],B[0][1],B[0][2]},{B[1][0],B[1][1],B[1][2]},{B[2][0],B[2][1],B[2][2]}}, 0.2f,0.9f,0.9f });
    tfaces.push_back({ {{B[0][0],B[0][1],B[0][2]},{B[2][0],B[2][1],B[2][2]},{B[3][0],B[3][1],B[3][2]}}, 0.2f,0.9f,0.9f });

    // Side faces (triangles)
    struct SideFace { int b0,b1; float r,g,b; };
    SideFace sides[4] = {
        {3,2, 1.0f,0.2f,0.2f},  // front  red
        {2,1, 0.3f,0.4f,1.0f},  // right  blue
        {1,0, 0.2f,0.8f,0.3f},  // back   green
        {0,3, 1.0f,0.9f,0.2f},  // left   yellow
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

    // White points: 4 base corners + apex
    std::vector<float> ptVerts;
    for (int i = 0; i < 4; i++) addWhite(ptVerts, B[i][0], B[i][1], B[i][2]);
    addWhite(ptVerts, A[0], A[1], A[2]);

    Mesh m{};
    // triangles
    glGenVertexArrays(1,&m.vao); glGenBuffers(1,&m.vbo); glGenBuffers(1,&m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER,m.vbo);
    glBufferData(GL_ARRAY_BUFFER,verts.size()*4,verts.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,triIdx.size()*4,triIdx.data(),GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*4,(void*)0);     glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*4,(void*)(3*4)); glEnableVertexAttribArray(1);
    m.triCount=(GLsizei)triIdx.size();

    // lines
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

    // points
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
    // reserved for future zoom
    (void)dy;
}

// ─── Main ──────────────────────────────────────────────────────────────────
int main()
{
    if(!glfwInit()){ std::cerr<<"GLFW init failed\n"; return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES,4);  // MSAA
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT,GL_TRUE);
#endif

    GLFWwindow* win = glfwCreateWindow(WIN_W, WIN_H,
        "Cube & Pyramid & Sphere — drag to rotate", nullptr, nullptr);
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

    GLuint prog = makeProgram();
    GLint  mvpLoc = glGetUniformLocation(prog, "MVP");

    Mesh cube    = buildCube();
    Mesh pyramid = buildPyramid();
    Sphere sphere(0.6f, 32, 32);  // ← Esfera

    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);

    // Cargar textura
    std::cout << "\n=== Loading cubemap texture ===" << std::endl;
    std::string imagePath = "./images/skybo.png";
    unsigned int cubemapTexture = TextureLoader::loadEquirectangularCubemap(imagePath);
    
    if (cubemapTexture == 0) {
        std::cout << "\nUsing procedural texture as fallback..." << std::endl;
        cubemapTexture = TextureLoader::createProceduralCubemap();
        std::cout << "✓ Procedural texture created successfully" << std::endl;
    } else {
        std::cout << "✓ Cubemap texture created successfully" << std::endl;
    }

    while(!glfwWindowShouldClose(win))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(prog);

        float aspect = (float)WIN_W / (float)WIN_H;
        glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(
            glm::vec3(0,0,3.5f),
            glm::vec3(0,0,0),
            glm::vec3(0,1,0));
        glm::mat4 rot  = glm::rotate(glm::mat4(1), glm::radians(rotX), glm::vec3(1,0,0));
              rot       = glm::rotate(rot,           glm::radians(rotY), glm::vec3(0,1,0));

        // ── Pyramid: left ──────────────────────────────────────────────
        glm::mat4 modelPyr = glm::translate(glm::mat4(1), glm::vec3(-1.2f, -0.4f, 0.0f));  // -1.2 en lugar de -0.8
        modelPyr = modelPyr * rot;
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(proj * view * modelPyr));
        drawMesh(pyramid);

        // ── Cube: center ──────────────────────────────────────────────
        glm::mat4 modelCube = glm::translate(glm::mat4(1), glm::vec3(0.0f, 0.0f, 0.0f));
        modelCube = modelCube * rot;
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(proj * view * modelCube));
        drawMesh(cube);

        // ── Sphere: right ──────────────────────────────────────────────
        glm::mat4 modelSphere = glm::translate(glm::mat4(1), glm::vec3(1.2f, 0.0f, 0.0f));  // 1.2 en lugar de 0.8
        modelSphere = modelSphere * rot;
        glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(proj * view * modelSphere));
        sphere.draw();

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}