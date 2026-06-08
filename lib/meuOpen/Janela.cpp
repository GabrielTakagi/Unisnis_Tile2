#include "Janela.hpp"

bool Janela::janelaInit()
{
    // Inicializa o GLFW
    if (!glfwInit()) {
        std::cerr << "Falha ao inicializar o GLFW" << std::endl;
        return -1;
    }

    // Cria a janela
    janela = glfwCreateWindow(ALTURA_JANELA, LARGURA_JANELA, NOME_JANELA, NULL, NULL);
    if (!janela) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(janela);

    // ATENÇÃO: Inicialize o GLEW APÓS criar o contexto da janela
    glewExperimental = GL_TRUE; // Garante o suporte ao pipeline moderno
    if (glewInit() != GLEW_OK) {
        std::cerr << "Falha ao inicializar o GLEW" << std::endl;
        return -1;
    }

    glfwSwapInterval(1);

    return 0;
}

GLFWwindow* Janela::getJanela()
{
    return janela;
}

void Janela::limpar()
{

    glClear(GL_COLOR_BUFFER_BIT);

}

void Janela::fehcar()
{

    glfwTerminate();

}

void Janela::trocarBuffer()
{

    glfwSwapBuffers(janela);

}
