#pragma once
#include "Fase.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        class Floresta:public Fase{
        private:
            void criarFundo();
            void criarEntidades();
            void criarInimigos(char letra,const sf::Vector2i pos);
            void criarObstaculos(char letra,const sf::Vector2i pos);
            void criarCavaleiros(sf::Vector2i pos);
            void criarPlataformas(sf::Vector2i pos);
        public:
            Floresta();
            ~Floresta();
        };
    }
}