#pragma once

#include "configTile.hpp"
#include "configTela.hpp"

#include "Shader.h"
#include <gl/glew.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <random>
#include <vector>

// Classe que representa o mapa de tiles e gerencia o desenho deles.
class MapaTile{

public:
    // Construtor que recebe o número de linhas, colunas e o mapa de IDs de terreno.
    MapaTile(GLuint linhas, GLuint colunas, std::vector<std::vector<int>> terreno2);
    ~MapaTile();

    // Desenha o mapa inteiro no frame atual.
    void carregarMapa();

    // Carrega e compila os shaders usados para desenhar os tiles.
    void carregarShader();

    // Configura a matriz de projeção e inicializa o VAO/VBO.
    void carregarConfig();

    // Desenha um tile individual na posição e cor solicitadas.
    void desenharTile(GLfloat posX, GLfloat posY, int cor);

    // Posição atual do jogador no mapa (linha e coluna).
    int playerI = 1; // Começa na linha 1
    int playerC = 1; // Começa na coluna 1

    // Move o jogador pelo mapa.
    void moverPlayer(int deltaI, int deltaC);

    // Altera o tipo do tile na posição atual do jogador.
    void alterarTileAtual(int novoTipo);

private:
    GLuint linhas, colunas;           // Tamanho do mapa em tiles.
    GLuint projLoc;                   // Localização do uniforme de projeção no shader.
    GLuint u_CorDoBloco;              // Localização do uniforme de cor do bloco.
    GLuint modelLoc;                  // Localização do uniforme de transformação do modelo.
    GLuint VAO, VBO;                  // Objetos de vértice para desenhar os tiles.
    glm::mat4 mapa2D;                 // Matriz de projeção ortográfica.
    Shader shaderPrograme;            // Objeto responsável por compilar os shaders.
    std::vector<std::vector<int>> terreno; // Matriz que guarda o tipo de cada tile.

    // Cria a geometria do quadrado/losango usado para cada tile.
    void criarPontosTile();

    // Define a cor do tile com base no ID do terreno.
    void escolherCorTerreno(int cor);
};