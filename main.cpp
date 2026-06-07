#include "configTela.hpp"
#include "Janela.hpp"
#include "MapaTile.hpp"
#include <iostream>

int main() {
    
    Janela janela;
    janela.janelaInit();

    MapaTile mapa(10,10);
    mapa.carregarShader();
    mapa.carregarConfig();

    // Loop principal da janela
    while (!glfwWindowShouldClose(janela.getJanela())) {
        janela.limpar();

        mapa.carregarMapa();


        janela.trocarBuffer();
        glfwPollEvents();
    }

    janela.fehcar();
    return 0;
}