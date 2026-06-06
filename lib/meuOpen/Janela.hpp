#pragma once

#include "configTela.hpp"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>

class Janela
{

public:
    bool janelaInit();
    GLFWwindow* getJanela();
    void limpar();
    void fehcar();
    void trocarBuffer();

private:
    GLFWwindow *janela;
};