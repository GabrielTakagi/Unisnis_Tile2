#include "MapaTile.hpp"

MapaTile::MapaTile(GLuint linhas, GLuint colunas, std::vector<std::vector<int>> terreno2)
{

    this->linhas = linhas;
    this->colunas = colunas;
    this->terreno = terreno2;
}

MapaTile::~MapaTile()
{
}

void MapaTile::carregarMapa()
{

    glUseProgram(shaderPrograme.get_program());
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(mapa2D));
    glBindVertexArray(VAO);

    GLfloat offsetX = POSICAO_INICIALX;
    GLfloat offsetY = POSICAO_INICIALY;

    for (int i = 0; i < linhas; i++)
    {

        for (int c = 0; c < colunas; c++)
        {

            GLfloat posX = (c - i) * (LARGURA_TILE / 2.0f) + offsetX;
            GLfloat posY = (c + i) * (ALTURA_TILE / 2.0f) + offsetY;

            desenharTile(posX, posY, terreno[i][c]);
        }
    }

    glBindVertexArray(0);
}

// carrega os arquivos shader
void MapaTile::carregarShader()
{

    shaderPrograme.carregar_arquivo("static/vMapShader.glsl", "static/fMapShader.glsl");
    modelLoc = glGetUniformLocation(shaderPrograme.get_program(), "u_Model");
    projLoc = glGetUniformLocation(shaderPrograme.get_program(), "u_Projecao");
    u_CorDoBloco = glGetUniformLocation(shaderPrograme.get_program(), "u_CorDoBloco");

    // 🔴 PRINT DE DIAGNÓSTICO (Olhe o terminal quando rodar!)
    printf("--- DIAGNOSTICO DE SHADER ---\n");
    printf("ID do Shader Program: %d\n", shaderPrograme.get_program());
    printf("Localizacao u_Projecao: %d\n", projLoc);
    printf("Localizacao u_Model: %d\n", modelLoc);
    printf("Localizacao u_CorDoBloco: %d\n", u_CorDoBloco);
    printf("-----------------------------\n");
}

// carrega o mapa e o VAO do quadrado utilizado
void MapaTile::carregarConfig()
{

    mapa2D = glm::ortho(0.0f, LARGURA_JANELA, 0.0f, ALTURA_JANELA);
    criarPontosTile();
}

// Desenhar
void MapaTile::desenharTile(GLfloat posX, GLfloat posY, int cor)
{

    // 1. Começa com a matriz identidade (limpa)
    glm::mat4 model = glm::mat4(1.0f);

    // 2. PRIMEIRO: Move para a posição final na tela (em pixels)
    model = glm::translate(model, glm::vec3(posX, posY, 0.0f));

    // 3. SEGUNDO: Aplica a rotação (se o objeto girar em torno do próprio eixo)
    // Para girar no próprio eixo com o pivô no topo-esquerdo, rotacionamos aqui

    //model = glm::rotate(model, glm::radians(30.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    // 4. TERCEIRO: Redimensiona o quadrado de 1x1 para o tamanho em pixels desejado
    model = glm::scale(model, glm::vec3(LARGURA_TILE, ALTURA_TILE, 1.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    // cor do tile
    escolherCorTerreno(cor);

    glDrawArrays(GL_TRIANGLES, 0, 6);
}

// cria o VAO do quadrado do tile
void MapaTile::criarPontosTile()
{

    GLfloat vertices[] = {
        // Triângulo 1 (Esquerdo -> Superior -> Direito) [A -> B -> C]
        0.0f, 0.5f, // Ponto Esquerdo (A)
        0.5f, 1.0f, // Ponto Superior (B)
        1.0f, 0.5f, // Ponto Direito (C)

        // Triângulo 2 (Esquerdo -> Direito -> Inferior) [A -> C -> D]
        0.0f, 0.5f, // Ponto Esquerdo (A)
        1.0f, 0.5f, // Ponto Direito (C)
        0.5f, 0.0f  // Ponto Inferior (D)
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Informamos ao OpenGL que estamos enviando 2 floats (X, Y)
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), (void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void MapaTile::escolherCorTerreno(int idDoBloco)
{

    glm::vec3 corTile(1.0f, 1.0f, 1.0f);

    if (idDoBloco == 0)
    {
        // Vazio / Preto
        corTile = glm::vec3(0.0f, 0.0f, 0.0f);
    }
    else if (idDoBloco == 1)
    {
        // Grama - Verde escuro/vivo
        corTile = glm::vec3(0.1f, 0.7f, 0.2f);
    }
    else if (idDoBloco == 2)
    {
        // Água - Azul oceano
        corTile = glm::vec3(0.0f, 0.4f, 0.8f);
    }
    else if (idDoBloco == 3)
    {
        // Areia - Amarelo areia/bege
        corTile = glm::vec3(0.9f, 0.8f, 0.5f);
    }
    else if (idDoBloco == 4)
    {
        // Rocha - Cinza escuro
        corTile = glm::vec3(0.5f, 0.5f, 0.5f);
    }
    else
    {
        // Caso use algum ID não configurado, pinta de Rosa Choque para indicar erro
        corTile = glm::vec3(1.0f, 0.0f, 1.0f);
    }

    glUniform3f(u_CorDoBloco, corTile.r, corTile.g, corTile.b);
}
