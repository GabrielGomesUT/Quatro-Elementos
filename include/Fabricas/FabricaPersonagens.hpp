#pragma once
#include "FabricaEntidade.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{
            class Jogador;
        }
    }

    namespace Fabricas{

        class FabricaPersonagem : public FabricaEntidade {
        private:
            Entidades::Personagens::Jogador* pJog1;
            Entidades::Personagens::Jogador* pJog2;
        public:
            FabricaPersonagem();
            ~FabricaPersonagem();
            Entidades::Entidade* criarEntidade(const IDs::ID ID, sf::Vector2f pos,sf::Vector2f tam);
        };
    }
}