#include "configTela.hpp"
#include "Janela.hpp"
#include "MapaTile.hpp"
#include <iostream>
#include <vector>

//comando para compilar com cmake: cd build(entrar na pasta build)   //  cmake --build .(compilar o projeto)   //  .\meuAPP.exe (rodar o projeto)

// Processa o teclado e altera a posição do jogador ou o tipo do tile atual.
void processarEntrada(GLFWwindow* window, MapaTile& mapa) {
    static double ultimoTempo = 0;
    double tempoAtual = glfwGetTime();
    
    // Limita a taxa de atualização do controle para não pular vários blocos de uma vez.
    if (tempoAtual - ultimoTempo < 0.18) return;

    int moveI = 0;
    int moveC = 0;
    bool pressionouBotao = false;

    // Verifica cada seta separadamente para permitir combinações diagonais.
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        moveI += 1;
        moveC += 1;
        pressionouBotao = true;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        moveI -= 1;
        moveC -= 1;
        pressionouBotao = true;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        moveI += 1;
        moveC -= 1;
        pressionouBotao = true;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        moveI -= 1;
        moveC += 1;
        pressionouBotao = true;
    }

    // Limita o deslocamento para apenas um bloco por clique.
    if (pressionouBotao) {
        if (moveI > 1)  moveI = 1;
        if (moveI < -1) moveI = -1;
        if (moveC > 1)  moveC = 1;
        if (moveC < -1) moveC = -1;

        mapa.moverPlayer(moveI, moveC);
        ultimoTempo = tempoAtual;
    }

    // Modo editor: altera o tipo do bloco atual usando teclas numéricas.
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) { mapa.alterarTileAtual(1); ultimoTempo = tempoAtual; } // Grama
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) { mapa.alterarTileAtual(2); ultimoTempo = tempoAtual; } // Água
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) { mapa.alterarTileAtual(3); ultimoTempo = tempoAtual; } // Areia
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) { mapa.alterarTileAtual(4); ultimoTempo = tempoAtual; } // Rocha
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) { mapa.alterarTileAtual(5); ultimoTempo = tempoAtual; } // Vazio
}

int main() {
    // Cria a janela do jogo e inicializa tudo que é necessário.
    Janela janela;
    janela.janelaInit();

    std::vector<std::vector<int>> terrenoMapa = {
        {3, 3, 3, 3, 3, 3, 3, 3, 3, 3}, 
        {3, 1, 1, 1, 1, 1, 1, 1, 1, 3}, 
        {3, 1, 2, 2, 1, 1, 1, 1, 1, 3}, 
        {3, 3, 3, 3, 3, 3, 3, 3, 3, 3}, 
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        {3, 3, 3, 3, 3, 3, 3, 3, 3, 3}  
    };

    MapaTile mapa(10, 10, terrenoMapa);
    mapa.carregarShader();
    mapa.carregarConfig();

    // Loop principal do jogo: atualiza a tela enquanto a janela não é fechada.
    while (!glfwWindowShouldClose(janela.getJanela())) {
        janela.limpar();
        processarEntrada(janela.getJanela(), mapa);
        mapa.carregarMapa();
        janela.trocarBuffer();
        glfwPollEvents();
    }

    janela.fechar();
    return 0;
}