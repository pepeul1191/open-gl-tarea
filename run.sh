#!/bin/bash

# build_and_run.sh - Script para compilar y ejecutar hw2_glfw

echo "=========================================="
echo "  Compilando hw2_glfw"
echo "=========================================="

# 1. Limpiar builds anteriores
echo "Limpiando builds anteriores..."
rm -rf build bin

# 2. Crear directorio build
echo "Creando directorio build..."
mkdir -p build

# 3. Configurar con CMake
echo "Configurando con CMake..."
cd build
cmake .. || {
    echo "ERROR: CMake falló"
    exit 1
}

# 4. Compilar
echo "Compilando..."
make -j$(nproc) || {
    echo "ERROR: Compilación falló"
    exit 1
}

# 5. Volver al directorio raíz
cd ..

# 6. Ejecutar
echo "=========================================="
echo "  Ejecutando hw2_glfw"
echo "=========================================="
if [ -f "bin/hw2_glfw" ]; then
    ./bin/hw2_glfw
else
    echo "ERROR: Ejecutable no encontrado en bin/hw2_glfw"
    exit 1
fi