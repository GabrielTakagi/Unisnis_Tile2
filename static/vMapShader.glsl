#version 330 core
layout (location = 0) in vec2 aPos; // Dado bruto do VBO (ex: pixel 64, 64)

uniform mat4 u_Projecao; // O seu glm::ortho

void main() {
    // 1. Faz a matemática para converter o pixel para o espaço do OpenGL (-1 a 1)
    // 2. Guarda o resultado na variável nativa 'gl_Position'
    gl_Position = u_Projecao * vec4(aPos, 0.0, 1.0);
}