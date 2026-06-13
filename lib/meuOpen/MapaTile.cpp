#include "MapaTile.hpp"

MapaTile::MapaTile(GLuint linhas, GLuint colunas, std::vector<std::vector<int>> terreno2)
{
    // Inicializa os atributos do mapa com o tamanho e o conteúdo fornecido.
    this->linhas = linhas;
    this->colunas = colunas;
    this->terreno = terreno2;
}

MapaTile::~MapaTile()
{
    // O destrutor permanece vazio porque o OpenGL libera os recursos por conta própria ao finalizar.
}

void MapaTile::carregarMapa()
{
    // Define o shader antes de desenhar os tiles.
    glUseProgram(shaderPrograme.get_program());
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(mapa2D));
    glBindVertexArray(VAO);

    GLfloat offsetX = POSICAO_INICIALX;
    GLfloat offsetY = POSICAO_INICIALY;

    // Itera por cada elemento da matriz de terreno.
    for (int i = 0; i < linhas; i++)
    {
        for (int c = 0; c < colunas; c++)
        {
            // Calcula a posição isométrica do tile na tela.
            GLfloat posX = (c - i) * (LARGURA_TILE / 2.0f) + offsetX;
            GLfloat posY = (c + i) * (ALTURA_TILE / 2.0f) + offsetY;

            // Desenha o personagem usando um ID de cor especial quando sua posição coincide com o tile.
            if (i == playerI && c == playerC) {
                desenharTile(posX, posY, 99);
            } else {
                desenharTile(posX, posY, terreno[i][c]);
            }
        }
    }
    glBindVertexArray(0);
}

void MapaTile::carregarShader()
{
    // Carrega e compila os shaders do arquivo.
    shaderPrograme.carregar_arquivo("static/vMapShader.glsl", "static/fMapShader.glsl");

    // Obtém os endereços dos uniforms definidos no shader.
    modelLoc = glGetUniformLocation(shaderPrograme.get_program(), "u_Model");
    projLoc = glGetUniformLocation(shaderPrograme.get_program(), "u_Projecao");
    u_CorDoBloco = glGetUniformLocation(shaderPrograme.get_program(), "u_CorDoBloco");

    // Diagnóstico para verificar se os shaders foram carregados corretamente.
    printf("--- DIAGNOSTICO DE SHADER ---\n");
    printf("ID do Shader Program: %d\n", shaderPrograme.get_program());
    printf("Localizacao u_Projecao: %d\n", projLoc);
    printf("Localizacao u_Model: %d\n", modelLoc);
    printf("Localizacao u_CorDoBloco: %d\n", u_CorDoBloco);
    printf("-----------------------------\n");
}

void MapaTile::carregarConfig()
{
    // Configura a projeção ortográfica para desenhar em coordenadas de janela.
    mapa2D = glm::ortho(0.0f, LARGURA_JANELA, 0.0f, ALTURA_JANELA);

    // Cria o VAO/VBO usado para desenhar cada tile.
    criarPontosTile();
}

void MapaTile::desenharTile(GLfloat posX, GLfloat posY, int cor)
{
    // Inicia a matriz de modelo com identidade.
    glm::mat4 model = glm::mat4(1.0f);

    // Move o tile para a posição correta da tela.
    model = glm::translate(model, glm::vec3(posX, posY, 0.0f));

    // Exemplo de rotação que está comentado. Pode ser ativado para girar o tile.
    // model = glm::rotate(model, glm::radians(30.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    // Ajusta o tamanho do tile usando as dimensões definidas em configTile.hpp.
    model = glm::scale(model, glm::vec3(LARGURA_TILE, ALTURA_TILE, 1.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    // Seta a cor do bloco antes de desenhar.
    escolherCorTerreno(cor);

    // Desenha dois triângulos formando o tile.
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void MapaTile::criarPontosTile()
{
    GLfloat vertices[] = {
        // Triângulo 1: A (esquerda), B (superior), C (direita)
        0.0f, 0.5f,
        0.5f, 1.0f,
        1.0f, 0.5f,

        // Triângulo 2: A (esquerda), C (direita), D (inferior)
        0.0f, 0.5f,
        1.0f, 0.5f,
        0.5f, 0.0f
    };

    // Cria o VAO/VBO para o quadrado do tile.
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Informa ao OpenGL que os dados de vértice têm 2 componentes (X, Y).
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void MapaTile::escolherCorTerreno(int idDoBloco)
{
    glm::vec3 corTile(1.0f, 1.0f, 1.0f);

    if (idDoBloco == 0){ corTile = glm::vec3(0.0f, 0.0f, 0.0f); }      // Vazio / Preto
    else if (idDoBloco == 1){ corTile = glm::vec3(0.1f, 0.7f, 0.2f); } // Grama
    else if (idDoBloco == 2){ corTile = glm::vec3(0.0f, 0.4f, 0.8f); } // Água
    else if (idDoBloco == 3){ corTile = glm::vec3(0.9f, 0.8f, 0.5f); } // Areia
    else if (idDoBloco == 4){ corTile = glm::vec3(0.5f, 0.5f, 0.5f); } // Pedra
    else if (idDoBloco == 99){ corTile = glm::vec3(1.0f, 0.0f, 1.0f); } // Jogador
    else { corTile = glm::vec3(1.0f, 1.0f, 1.0f); } // Branco para IDs desconhecidos

    glUniform3f(u_CorDoBloco, corTile.r, corTile.g, corTile.b);
}

void MapaTile::moverPlayer(int deltaI, int deltaC) {
    int novoI = playerI + deltaI;
    int novoC = playerC + deltaC;

    // Verifica se o novo destino está dentro dos limites do mapa.
    if (novoI >= 0 && novoI < linhas && novoC >= 0 && novoC < colunas) {
        playerI = novoI;
        playerC = novoC;
    }
}

void MapaTile::alterarTileAtual(int novoTipo) {
    // Altera o tipo do tile que está na posição atual do jogador.
    terreno[playerI][playerC] = novoTipo;
}

