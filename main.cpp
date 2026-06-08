#include "configTela.hpp"
#include "Janela.hpp"
#include "MapaTile.hpp"
#include <iostream>
#include <vector>

int main() {
    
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

    MapaTile mapa(10,10, terrenoMapa);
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