sudo apt-get install libglfw3-dev libglew-dev libfreeimage-dev
g++ -o hw2_glfw hw2_glfw.cpp shaders.cpp lib/glfw/deps/glad_gl.c -I. -I./lib/glfw/deps -lglfw -lGL -lfreeimage


# 1. Crear enlace simbólico para gl.h
cd /home/pepe/Documents/UNMSM/2026-1/Topicos\ Avanzados\ de\ Computación/hw2-glfw
ln -s lib/glad/include/glad/glad.h lib/glad/include/glad/gl.h

# 2. Corregir gladLoadGL en hw2_glfw.cpp
sed -i 's/gladLoadGL(glfwGetProcAddress)/gladLoadGL()/g' hw2_glfw.cpp

# 3. Limpiar y recompilar
rm -rf build bin
mkdir build && cd build
cmake ..
make -j$(nproc)

# 4. Ejecutar
./hw2_glfw