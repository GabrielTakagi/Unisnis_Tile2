#include "configTela.hpp"
#include "Janela.hpp"
#include <iostream>

int main() {
    
    Janela janela;
    janela.janelaInit();

    // Loop principal da janela
    while (!glfwWindowShouldClose(janela.getJanela())) {
        janela.limpar();

        

        janela.trocarBuffer();
        glfwPollEvents();
    }

    janela.fehcar();
    return 0;
}