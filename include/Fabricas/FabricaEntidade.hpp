#pragma once
#include "../Entidades/Entidade.hpp"

namespace Quatro_Elementos{

    namespace Entidades{
        class Piso;
    }

    namespace Fabricas{

        class FabricaEntidade {
        protected:
            int quantidade;

        public:
            FabricaEntidade();
            virtual ~FabricaEntidade();
            Entidades::Piso* criarPiso(sf::Vector2f pos, sf::Vector2f tam);
            virtual Entidades::Entidade* criarEntidade(const IDs::ID ID, sf::Vector2f pos, sf::Vector2f tam) = 0;
        };
    }
}