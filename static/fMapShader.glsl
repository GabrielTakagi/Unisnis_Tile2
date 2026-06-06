#version 330 core
out vec4 FragColor; // Variável de saída que define a cor do pixel atual

uniform vec3 u_CorDoBloco; // Uma cor enviada pelo C++ (ex: verde para grama)

void main() {
    // Define a cor final do pixel atual (Vermelho, Verde, Azul, Alfa/Opacidade)
    FragColor = vec4(u_CorDoBloco, 1.0); 
}