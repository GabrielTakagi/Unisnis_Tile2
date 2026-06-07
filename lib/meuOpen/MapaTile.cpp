#include "MapaTile.hpp"

MapaTile::MapaTile(GLuint linhas, GLuint colunas)
{

    this->linhas = linhas;
    this->colunas = colunas;

}

MapaTile::~MapaTile()
{
}

void MapaTile::carregarMapa()
{

    glUseProgram(shaderPrograme.get_program());
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(mapa2D));
    glBindVertexArray(VAO);

    //for (int i = 0; i < linhas; i++){

    //    for(int c = 0; c < colunas; c++){


    //    }

    //}

    desenharTile(50.0f, 50.0f);

    glBindVertexArray(0);


}

//carrega os arquivos shader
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

//carrega o mapa e o VAO do quadrado utilizado
void MapaTile::carregarConfig()
{

    mapa2D = glm::ortho(0.0f, 800.0f, 0.0f, 400.0f);
    criarPontosTile();

}

//Desenhar 
void MapaTile::desenharTile(GLfloat posX, GLfloat posY)
{

    // 1. Começa com a matriz identidade (limpa)
    glm::mat4 model = glm::mat4(1.0f);

    // 2. PRIMEIRO: Move para a posição final na tela (em pixels)
    model = glm::translate(model, glm::vec3(posX, posY, 0.0f));

    // 3. SEGUNDO: Aplica a rotação (se o objeto girar em torno do próprio eixo)
    // Para girar no próprio eixo com o pivô no topo-esquerdo, rotacionamos aqui
    model = glm::rotate(model, glm::radians(30.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    

    // 4. TERCEIRO: Redimensiona o quadrado de 1x1 para o tamanho em pixels desejado
    model = glm::scale(model, glm::vec3(LARGURA_TILE, ALTURA_TILE, 1.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    //cor do tile
    glm::vec3 corObjeto(0.0f, 0.8f, 0.6f);
    glUniform3f(u_CorDoBloco, corObjeto.r, corObjeto.g, corObjeto.b);

    glDrawArrays(GL_TRIANGLES, 0, 6);

}

//cria o VAO do quadrado do tile
void MapaTile::criarPontosTile()
{   
    
    GLfloat vertices[] = {
        // Triângulo 1
        0.0f, 0.0f,  // Superior Esquerdo
        1.0f, 0.0f,  // Superior Direito
        0.0f, 1.0f,  // Inferior Esquerdo
    
        // Triângulo 2
        1.0f, 0.0f,  // Superior Direito
        1.0f, 1.0f,  // Inferior Direito
        0.0f, 1.0f   // Inferior Esquerdo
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