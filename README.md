# Simulador y Verificador Formal de Problemas Típicos

## Requisitos previos

- Compilador con soporte para **C++20** (`g++ >= 11` o `clang++ >= 14`)
- **CMake** (`>= 3.20`)
- **OpenGL** y dependencias de desarrollo de ventanas (X11 / Wayland en Linux)
- Conexión a internet en la primera compilación (CMake descarga automáticamente `GLFW 3.4` y `Dear ImGui v1.91.5`)

## Compilación y Ejecución

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release

cmake --build build -j

./build/problemas_tipicos_ui
```
