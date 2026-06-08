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

class MapaTile{

    public:
        MapaTile(GLuint linhas, GLuint colunas, std::vector<std::vector<int>> terreno2);
        ~MapaTile();
        void carregarMapa();
        void carregarShader();
        void carregarConfig();
        void desenharTile(GLfloat posX, GLfloat posY, int cor);


    private:

        GLuint linhas,colunas, projLoc, u_CorDoBloco, modelLoc;
        GLuint VAO, VBO;
        glm::mat4 mapa2D;
        Shader shaderPrograme;
        std::vector<std::vector<int>> terreno;

        void criarPontosTile();
        void escolherCorTerreno(int cor);

};