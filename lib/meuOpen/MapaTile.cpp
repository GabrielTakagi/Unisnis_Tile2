#include "MapaTile.hpp"

MapaTile::MapaTile(GLuint linhas, GLuint colunas)
{

    linhas = linhas;
    colunas = colunas;

}

void MapaTile::carregarMapa()
{

    glUseProgram(shaderPrograme.get_program());
    glBindVertexArray(VAO);

    for (int i = 0; i < linhas; i++){

        for(int c = 0; c < colunas; c++){


        }

    }


}

void MapaTile::carregarShader()
{

    shaderPrograme.carregar_arquivo()

}

void MapaTile::carregarConfig()
{

    mapa2D = glm::ortho(0.0f, 800.0f, 0.0f, 400.0f);
    criarPontosTile();

}

//cria o VAO do quadrado do tile
void MapaTile::criarPontosTile()
{   
    
    GLfloat vertices[] = {
    // Triângulo 1
       0.0f,   0.0f,  // Superior Esquerdo
      64.0f,   0.0f,  // Superior Direito
       0.0f,  64.0f,  // Inferior Esquerdo
    
    // Triângulo 2
      64.0f,   0.0f,  // Superior Direito
      64.0f,  64.0f,  // Inferior Direito
       0.0f,  64.0f   // Inferior Esquerdo
    };
    
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Informamos ao OpenGL que estamos enviando 2 floats (X, Y)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

}