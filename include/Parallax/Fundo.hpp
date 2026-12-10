#pragma once
#include "../Ente.hpp"
#include "Camada.hpp"

namespace Quatro_Elementos{

    namespace Parallax{

        class Fundo : public Ente{
        private:
            sf::Vector2f posAnteriorCamera;
            std::vector<Camada*> camadas;
        public:
            Fundo();
            ~Fundo();
            void desenharCamadas();
            void addCamada(const char* caminhoTextura, const float vel);
            void executar();
        };
    }
}