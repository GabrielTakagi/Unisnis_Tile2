#include "MapaTile.hpp"

MapaTile::MapaTile()
{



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

void MapaTile::carregarMatriz()
{

    mapa2D = glm::ortho(0.0f, 800.0f, 0.0f, 400.0f);

}

std::vector<GLfloat> MapaTile::criarPontosTile(GLfloat x, GLfloat y)
{   
    std::vector<GLfloat> posicoes;

    posicoes.push_back(x);
    posicoes.push_back(y+TH/2);
    posicoes.push_back(x+TW/2);
    posicoes.push_back(y+TH);
    posicoes.push_back(x+TW);
    posicoes.push_back(y+TH/2);
    posicoes.push_back(x+TW/2);
    posicoes.push_back(y);

    return posicoes;

}