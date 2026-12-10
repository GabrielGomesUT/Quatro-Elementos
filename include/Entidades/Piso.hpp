#pragma once
#include "Entidade.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{

            class Personagem;
            class Jogador;
        }

        class Piso:public Entidade{
        private:
            bool ajuda;
            sf::Texture* textura;
        public:
            Piso(const sf::Vector2f pos, const sf::Vector2f tam);
            ~Piso();
            //void inicializa(std::ifstream& buffer);
            void colisao(Personagens::Personagem* pPer,sf::Vector2f ds);
            void ajudar(Entidades::Personagens::Jogador* pJ);
            void executar();
            void salvar();
        }; 
    }
}
